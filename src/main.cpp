// A Bluetooth trackball on an ESP-WROOM-32 with a PMW3610 sensor. See docs/bench-test.md.
#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

#include <atomic>

#include "button.h"
#include "pins.h"
#include "pmw3610.h"
#include "report.h"
#include "sensor_bus.h"
#include "wheel.h"

constexpr char kName[] = "ESP32 Trackball";
constexpr uint16_t kCpi = 800;         // pointer speed: 200 to 3200, in steps of 200
constexpr bool kInvertX = false;       // set these on the bench: they depend on how the sensor is mounted
constexpr bool kInvertY = false;
constexpr uint32_t kReportEveryMs = 8;
constexpr uint32_t kSensorRetryMs = 2000;
constexpr int kButtons = sizeof kButtonPins / sizeof kButtonPins[0];

SensorBus bus;
Pmw3610<SensorBus> sensor(bus);
Button buttons[kButtons];
Wheel wheel;
MouseReport report;
NimBLECharacteristic* input = nullptr;
bool sensorReady = false;
std::atomic<bool> connected{false}, freshLink{false};

struct Link : NimBLEServerCallbacks {
  void onConnect(NimBLEServer* server, NimBLEConnInfo& info) override {
    server->updateConnParams(info.getConnHandle(), 6, 12, 0, 200);  // ask for 7.5 to 15 ms between reports
    freshLink = true;
    connected = true;
    Serial.println("bluetooth: connected");
  }
  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int reason) override {
    connected = false;
    Serial.printf("bluetooth: disconnected (%d), waiting for the computer\n", reason);
  }
} bleLink;

void startSensor() {
  const SensorStatus status = sensor.begin(kCpi);
  sensorReady = status == SensorStatus::Ok;
  if (sensorReady) {
    Serial.println("sensor: ok, product ID 0x3E");
  } else if (status == SensorStatus::WrongId) {
    Serial.printf("sensor: product ID 0x%02X, expected 0x3E. Check SDIO, SCLK, nCS, 3V3 and GND.\n",
                  sensor.productId());
  } else {
    Serial.println("sensor: right chip, but it failed its start-up test. Check its 3V3 supply.");
  }
}

void startBluetooth() {
  NimBLEDevice::init(kName);
  NimBLEDevice::setSecurityAuth(true, false, true);  // remember the computer; no PIN, a mouse can't show one
  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(&bleLink, false);
  server->advertiseOnDisconnect(true);

  static NimBLEHIDDevice hid(server);
  input = hid.getInputReport(kMouseReportId);
  hid.setManufacturer("dvystrcil");
  hid.setPnp(0x01, 0x02E5, 0x0001, 0x0001);  // Bluetooth SIG company ID of the chip's maker, Espressif
  hid.setHidInfo(0x00, 0x01);
  hid.setReportMap(const_cast<uint8_t*>(kMouseDescriptor), sizeof kMouseDescriptor);
  hid.startServices();

  NimBLEAdvertising* adv = NimBLEDevice::getAdvertising();
  adv->setAppearance(HID_MOUSE);
  adv->addServiceUUID(hid.getHidService()->getUUID());
  adv->setName(kName);
  adv->enableScanResponse(true);
  adv->start();
  Serial.printf("bluetooth: pair with \"%s\"\n", kName);
}

void setup() {
  Serial.begin(115200);
  for (int pin : kButtonPins) pinMode(pin, INPUT_PULLUP);
  pinMode(kPinWheelA, INPUT_PULLUP);
  pinMode(kPinWheelB, INPUT_PULLUP);
  bus.begin();
  delay(50);
  startSensor();
  startBluetooth();
}

void loop() {
  const uint32_t now = millis();

  static uint32_t lastTry = now;
  if (!sensorReady && now - lastTry >= kSensorRetryMs) {  // so a loose wire can be fixed without a restart
    lastTry = now;
    startSensor();
  }

  if (freshLink.exchange(false)) report.reset();

  if (sensorReady && bus.motionWaiting()) {
    const Motion m = sensor.readMotion();
    if (m.moved) report.move(kInvertX ? -m.dx : m.dx, kInvertY ? -m.dy : m.dy);
  }
  uint8_t mask = 0;
  for (int i = 0; i < kButtons; i++) {
    if (buttons[i].update(digitalRead(kButtonPins[i]) == LOW, now)) mask |= 1 << i;
  }
  report.setButtons(mask);
  report.scroll(wheel.update(digitalRead(kPinWheelA) == LOW, digitalRead(kPinWheelB) == LOW));

  static uint32_t lastReport = 0;
  if (now - lastReport >= kReportEveryMs) {
    lastReport = now;
    uint8_t out[MouseReport::kSize];
    if (!connected) report.reset();
    else if (report.take(out)) {
      input->setValue(out, sizeof out);
      input->notify();
    }
  }
  delayMicroseconds(200);
}
