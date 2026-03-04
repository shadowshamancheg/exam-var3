/**
 * @file variant_09_tests.cpp
 * @brief Тесты для Варианта 09
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_09.h"
}

/* --- Задача 1: str_is_digit_only --- */
TEST(V09_IsDigit, AllDigits) { EXPECT_EQ(str_is_digit_only("12345"), 1); }
TEST(V09_IsDigit, HasLetter) { EXPECT_EQ(str_is_digit_only("12a3"), 0); }
TEST(V09_IsDigit, Empty) { EXPECT_EQ(str_is_digit_only(""), 0); }
TEST(V09_IsDigit, Single) { EXPECT_EQ(str_is_digit_only("0"), 1); }

/* --- Задача 2: str_to_int --- */
TEST(V09_ToInt, Positive) { EXPECT_EQ(str_to_int("42"), 42); }
TEST(V09_ToInt, Negative) { EXPECT_EQ(str_to_int("-7"), -7); }
TEST(V09_ToInt, Zero) { EXPECT_EQ(str_to_int("0"), 0); }
TEST(V09_ToInt, Large) { EXPECT_EQ(str_to_int("100"), 100); }

/* --- Задача 3: find_second_max --- */
TEST(V09_SecMax, Basic) {
  double a[] = {3, 1, 4, 1, 5};
  EXPECT_DOUBLE_EQ(find_second_max(a, 5), 4.0);
}
TEST(V09_SecMax, Two) {
  double a[] = {1, 2};
  EXPECT_DOUBLE_EQ(find_second_max(a, 2), 1.0);
}
TEST(V09_SecMax, MaxFirst) {
  double a[] = {9, 3, 7};
  EXPECT_DOUBLE_EQ(find_second_max(a, 3), 7.0);
}

/* --- Задача 4: double_via_ptr --- */
TEST(V09_Double, Pos) {
  double x = 5.0;
  double_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, 10.0);
}
TEST(V09_Double, Neg) {
  double x = -3.0;
  double_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, -6.0);
}
TEST(V09_Double, Zero) {
  double x = 0.0;
  double_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, 0.0);
}

/* --- Задача 5: apply_threshold --- */
static double identity(double x) { return x; }

TEST(V09_Threshold, ZeroNeg) {
  double a[] = {-1, 2, -3, 4};
  apply_threshold(a, 4, identity, 0.0);
  EXPECT_DOUBLE_EQ(a[0], 0);
  EXPECT_DOUBLE_EQ(a[1], 2);
  EXPECT_DOUBLE_EQ(a[2], 0);
  EXPECT_DOUBLE_EQ(a[3], 4);
}
TEST(V09_Threshold, AllBelow) {
  double a[] = {1, 2, 3};
  apply_threshold(a, 3, identity, 5.0);
  EXPECT_DOUBLE_EQ(a[0], 0);
  EXPECT_DOUBLE_EQ(a[1], 0);
  EXPECT_DOUBLE_EQ(a[2], 0);
}

/* --- Задача 6: Pipeline / run_pipeline --- */
static double neg9(double x) { return -x; }
static double dbl9(double x) { return x * 2.0; }

TEST(V09_Pipeline, BothStages) {
  Pipeline p;
  std::strncpy(p.name, "neg+dbl", 32);
  p.stage1 = neg9;
  p.stage2 = dbl9;
  EXPECT_DOUBLE_EQ(run_pipeline(&p, 3.0), -6.0);
}
TEST(V09_Pipeline, NullStage1) {
  Pipeline p;
  std::strncpy(p.name, "dbl", 32);
  p.stage1 = nullptr;
  p.stage2 = dbl9;
  EXPECT_DOUBLE_EQ(run_pipeline(&p, 5.0), 10.0);
}
TEST(V09_Pipeline, NullStage2) {
  Pipeline p;
  std::strncpy(p.name, "neg", 32);
  p.stage1 = neg9;
  p.stage2 = nullptr;
  EXPECT_DOUBLE_EQ(run_pipeline(&p, 4.0), -4.0);
}
TEST(V09_Pipeline, BothNull) {
  Pipeline p;
  std::strncpy(p.name, "id", 32);
  p.stage1 = nullptr;
  p.stage2 = nullptr;
  EXPECT_DOUBLE_EQ(run_pipeline(&p, 7.0), 7.0);
}
