/**
 * @file variant_08_tests.cpp
 * @brief Тесты для Варианта 08
 */
#include <cmath>
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_08.h"
}

/* --- Задача 1: str_count_words --- */
TEST(V08_Words, Basic) { EXPECT_EQ(str_count_words("hello world foo"), 3); }
TEST(V08_Words, Single) { EXPECT_EQ(str_count_words("hello"), 1); }
TEST(V08_Words, Empty) { EXPECT_EQ(str_count_words(""), 0); }
TEST(V08_Words, ExtraSpaces) { EXPECT_EQ(str_count_words("  hi  there  "), 2); }
TEST(V08_Words, OnlySpaces) { EXPECT_EQ(str_count_words("   "), 0); }

/* --- Задача 2: str_replace_char --- */
TEST(V08_Replace, Basic) {
  char s[] = "banana";
  str_replace_char(s, 'a', 'o');
  EXPECT_STREQ(s, "bonono");
}
TEST(V08_Replace, None) {
  char s[] = "hello";
  str_replace_char(s, 'z', 'x');
  EXPECT_STREQ(s, "hello");
}
TEST(V08_Replace, All) {
  char s[] = "aaa";
  str_replace_char(s, 'a', 'b');
  EXPECT_STREQ(s, "bbb");
}

/* --- Задача 3: compute_variance --- */
TEST(V08_Var, Uniform) {
  double a[] = {4, 4, 4, 4};
  EXPECT_DOUBLE_EQ(compute_variance(a, 4), 0.0);
}
TEST(V08_Var, Known) {
  double a[] = {2, 4, 4, 4, 5, 5, 7, 9};
  EXPECT_NEAR(compute_variance(a, 8), 4.0, 1e-9);
}
TEST(V08_Var, Single) {
  double a[] = {42};
  EXPECT_DOUBLE_EQ(compute_variance(a, 1), 0.0);
}

/* --- Задача 4: swap_float --- */
TEST(V08_SwapF, Basic) {
  float a = 1.5f, b = 2.5f;
  swap_float(&a, &b);
  EXPECT_FLOAT_EQ(a, 2.5f);
  EXPECT_FLOAT_EQ(b, 1.5f);
}
TEST(V08_SwapF, Neg) {
  float a = -1.0f, b = 3.0f;
  swap_float(&a, &b);
  EXPECT_FLOAT_EQ(a, 3.0f);
  EXPECT_FLOAT_EQ(b, -1.0f);
}

/* --- Задача 5: partition_count --- */
static int is_p(double x) { return x > 0; }

TEST(V08_Part, Basic) {
  double a[] = {1, -2, 3, -4};
  int p, n;
  partition_count(a, 4, is_p, &p, &n);
  EXPECT_EQ(p, 2);
  EXPECT_EQ(n, 2);
}
TEST(V08_Part, AllPos) {
  double a[] = {1, 2, 3};
  int p, n;
  partition_count(a, 3, is_p, &p, &n);
  EXPECT_EQ(p, 3);
  EXPECT_EQ(n, 0);
}
TEST(V08_Part, AllNeg) {
  double a[] = {-1, -2};
  int p, n;
  partition_count(a, 2, is_p, &p, &n);
  EXPECT_EQ(p, 0);
  EXPECT_EQ(n, 2);
}

/* --- Задача 6: Formatter / format_all --- */
static double triple(double x) { return x * 3.0; }

TEST(V08_Format, Basic) {
  Formatter f;
  std::strncpy(f.name, "x3", 32);
  f.fmt = triple;
  f.applied_count = 0;
  double arr[] = {1, 2, 3};
  format_all(&f, arr, 3);
  EXPECT_DOUBLE_EQ(arr[0], 3);
  EXPECT_DOUBLE_EQ(arr[1], 6);
  EXPECT_DOUBLE_EQ(arr[2], 9);
  EXPECT_EQ(f.applied_count, 3);
}
TEST(V08_Format, Accumulate) {
  Formatter f;
  std::strncpy(f.name, "x3", 32);
  f.fmt = triple;
  f.applied_count = 2;
  double arr[] = {1};
  format_all(&f, arr, 1);
  EXPECT_EQ(f.applied_count, 3);
}
TEST(V08_Format, NullFmt) {
  Formatter f;
  std::strncpy(f.name, "null", 32);
  f.fmt = nullptr;
  f.applied_count = 0;
  double arr[] = {5, 6};
  format_all(&f, arr, 2);
  EXPECT_DOUBLE_EQ(arr[0], 5);
  EXPECT_DOUBLE_EQ(arr[1], 6);
}
