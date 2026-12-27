// The smallest test helper that still reports the values. Never compiled out, unlike assert().
#pragma once
#include <cstdint>
#include <cstdio>

inline int g_failed = 0, g_checks = 0;
#define CHECK(c) do { g_checks++; if (!(c)) { g_failed++; \
  std::printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define CHECK_EQ(a, b) do { g_checks++; long x_ = (long)(a), y_ = (long)(b); if (x_ != y_) { g_failed++; \
  std::printf("  FAIL %s:%d: %s is %ld, expected %ld\n", __FILE__, __LINE__, #a, x_, y_); } } while (0)
inline int finish(const char* name) {
  std::printf("%s %s: %d checks, %d failed\n", g_failed ? "FAIL" : "PASS", name, g_checks, g_failed);
  return g_failed ? 1 : 0;
}
