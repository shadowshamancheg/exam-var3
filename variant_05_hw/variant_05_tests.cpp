/**
 * @file variant_05_tests.cpp
 * @brief Тесты для Варианта 05
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_05.h"
}

/* --- Задача 1: str_trim_right --- */
TEST(V05_Trim, Trailing) {
  char s[] = "hello   ";
  str_trim_right(s);
  EXPECT_STREQ(s, "hello");
}
TEST(V05_Trim, NoTrail) {
  char s[] = "hello";
  str_trim_right(s);
  EXPECT_STREQ(s, "hello");
}
TEST(V05_Trim, AllSpaces) {
  char s[] = "   ";
  str_trim_right(s);
  EXPECT_STREQ(s, "");
}
TEST(V05_Trim, Empty) {
  char s[] = "";
  str_trim_right(s);
  EXPECT_STREQ(s, "");
}

/* --- Задача 2: str_starts_with --- */
TEST(V05_StartsWith, Yes) { EXPECT_EQ(str_starts_with("foobar", "foo"), 1); }
TEST(V05_StartsWith, No) { EXPECT_EQ(str_starts_with("foobar", "bar"), 0); }
TEST(V05_StartsWith, Empty) { EXPECT_EQ(str_starts_with("hello", ""), 1); }
TEST(V05_StartsWith, Same) { EXPECT_EQ(str_starts_with("abc", "abc"), 1); }
TEST(V05_StartsWith, Longer) { EXPECT_EQ(str_starts_with("ab", "abc"), 0); }

/* --- Задача 3: array_norm_sq --- */
TEST(V05_NormSq, Basic) {
  double a[] = {3, 4};
  EXPECT_DOUBLE_EQ(array_norm_sq(a, 2), 25.0);
}
TEST(V05_NormSq, Single) {
  double a[] = {5};
  EXPECT_DOUBLE_EQ(array_norm_sq(a, 1), 25.0);
}
TEST(V05_NormSq, Zeros) {
  double a[] = {0, 0, 0};
  EXPECT_DOUBLE_EQ(array_norm_sq(a, 3), 0.0);
}

/* --- Задача 4: scale_via_ptr --- */
TEST(V05_Scale, Double) {
  double x = 3.0;
  scale_via_ptr(&x, 2.0);
  EXPECT_DOUBLE_EQ(x, 6.0);
}
TEST(V05_Scale, Half) {
  double x = 10.0;
  scale_via_ptr(&x, 0.5);
  EXPECT_DOUBLE_EQ(x, 5.0);
}
TEST(V05_Scale, Zero) {
  double x = 99.0;
  scale_via_ptr(&x, 0.0);
  EXPECT_DOUBLE_EQ(x, 0.0);
}

/* --- Задача 5: reduce --- */
static double add_r(double a, double b) { return a + b; }
static double mul_r(double a, double b) { return a * b; }

TEST(V05_Reduce, Sum) {
  double a[] = {1, 2, 3, 4};
  EXPECT_DOUBLE_EQ(reduce(a, 4, 0.0, add_r), 10.0);
}
TEST(V05_Reduce, Product) {
  double a[] = {1, 2, 3, 4};
  EXPECT_DOUBLE_EQ(reduce(a, 4, 1.0, mul_r), 24.0);
}
TEST(V05_Reduce, InitVal) {
  double a[] = {5};
  EXPECT_DOUBLE_EQ(reduce(a, 1, 10.0, add_r), 15.0);
}

/* --- Задача 6: Filter / count_filtered --- */
static int is_pos2(double x) { return x > 0; }

TEST(V05_Filter, CountPos) {
  double arr[] = {1, -2, 3, -4, 5};
  Filter f;
  std::strncpy(f.name, "pos", 32);
  f.pred = is_pos2;
  f.matched_count = 0;
  int r = count_filtered(&f, arr, 5);
  EXPECT_EQ(r, 3);
  EXPECT_EQ(f.matched_count, 3);
}
TEST(V05_Filter, NullPred) {
  double arr[] = {1, 2, 3};
  Filter f;
  std::strncpy(f.name, "null", 32);
  f.pred = nullptr;
  f.matched_count = 9;
  EXPECT_EQ(count_filtered(&f, arr, 3), 0);
}
