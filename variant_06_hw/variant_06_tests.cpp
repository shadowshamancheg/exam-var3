/**
 * @file variant_06_tests.cpp
 * @brief Тесты для Варианта 06
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_06.h"
}

/* --- Задача 1: str_find_char --- */
TEST(V06_FindChar, Found) { EXPECT_EQ(str_find_char("hello", 'l'), 2); }
TEST(V06_FindChar, First) { EXPECT_EQ(str_find_char("hello", 'h'), 0); }
TEST(V06_FindChar, Last) { EXPECT_EQ(str_find_char("hello", 'o'), 4); }
TEST(V06_FindChar, NotFound) { EXPECT_EQ(str_find_char("hello", 'z'), -1); }
TEST(V06_FindChar, Empty) { EXPECT_EQ(str_find_char("", 'a'), -1); }

/* --- Задача 2: str_fill --- */
TEST(V06_Fill, Basic) {
  char b[8];
  str_fill(b, 'x', 4);
  EXPECT_STREQ(b, "xxxx");
}
TEST(V06_Fill, Single) {
  char b[4];
  str_fill(b, 'a', 1);
  EXPECT_STREQ(b, "a");
}
TEST(V06_Fill, Zero) {
  char b[4] = "zzz";
  str_fill(b, 'q', 0);
  EXPECT_STREQ(b, "");
}

/* --- Задача 3: clamp_array --- */
TEST(V06_Clamp, Basic) {
  double a[] = {-1, 5, 3};
  clamp_array(a, 3, 0.0, 4.0);
  EXPECT_DOUBLE_EQ(a[0], 0);
  EXPECT_DOUBLE_EQ(a[1], 4);
  EXPECT_DOUBLE_EQ(a[2], 3);
}
TEST(V06_Clamp, AllIn) {
  double a[] = {1, 2, 3};
  clamp_array(a, 3, 0.0, 5.0);
  EXPECT_DOUBLE_EQ(a[0], 1);
  EXPECT_DOUBLE_EQ(a[1], 2);
  EXPECT_DOUBLE_EQ(a[2], 3);
}

/* --- Задача 4: increment_via_ptr --- */
TEST(V06_Incr, Positive) {
  double x = 3.0;
  increment_via_ptr(&x, 2.0);
  EXPECT_DOUBLE_EQ(x, 5.0);
}
TEST(V06_Incr, Negative) {
  double x = 5.0;
  increment_via_ptr(&x, -1.5);
  EXPECT_DOUBLE_EQ(x, 3.5);
}
TEST(V06_Incr, Zero) {
  double x = 4.0;
  increment_via_ptr(&x, 0.0);
  EXPECT_DOUBLE_EQ(x, 4.0);
}

/* --- Задача 5: map_indexed --- */
static double add_idx(double v, int i) { return v + (double)i; }

TEST(V06_MapIdx, Basic) {
  double a[] = {10, 20, 30};
  map_indexed(a, 3, add_idx);
  EXPECT_DOUBLE_EQ(a[0], 10);
  EXPECT_DOUBLE_EQ(a[1], 21);
  EXPECT_DOUBLE_EQ(a[2], 32);
}

/* --- Задача 6: Counter / counted_apply --- */
static double neg_fn(double x) { return -x; }

TEST(V06_Counter, Basic) {
  Counter c;
  std::strncpy(c.name, "neg", 32);
  c.op = neg_fn;
  c.call_count = 0;
  EXPECT_DOUBLE_EQ(counted_apply(&c, 5.0), -5.0);
  EXPECT_EQ(c.call_count, 1);
  counted_apply(&c, 3.0);
  EXPECT_EQ(c.call_count, 2);
}
TEST(V06_Counter, NullOp) {
  Counter c;
  std::strncpy(c.name, "null", 32);
  c.op = nullptr;
  c.call_count = 0;
  EXPECT_DOUBLE_EQ(counted_apply(&c, 5.0), 0.0);
  EXPECT_EQ(c.call_count, 0);
}
