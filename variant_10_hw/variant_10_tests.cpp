/**
 * @file variant_10_tests.cpp
 * @brief Тесты для Варианта 10
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_10.h"
}

/* --- Задача 1: str_has_char --- */
TEST(V10_HasChar, Found) { EXPECT_EQ(str_has_char("hello", 'l'), 1); }
TEST(V10_HasChar, NotFound) { EXPECT_EQ(str_has_char("hello", 'z'), 0); }
TEST(V10_HasChar, Empty) { EXPECT_EQ(str_has_char("", 'a'), 0); }
TEST(V10_HasChar, First) { EXPECT_EQ(str_has_char("abc", 'a'), 1); }

/* --- Задача 2: str_to_upper_at --- */
TEST(V10_UpperAt, Mid) {
  char s[] = "hello";
  str_to_upper_at(s, 1);
  EXPECT_STREQ(s, "hEllo");
}
TEST(V10_UpperAt, Zero) {
  char s[] = "hello";
  str_to_upper_at(s, 0);
  EXPECT_STREQ(s, "Hello");
}
TEST(V10_UpperAt, OutRange) {
  char s[] = "hi";
  str_to_upper_at(s, 5);
  EXPECT_STREQ(s, "hi");
}

/* --- Задача 3: multiply_array --- */
TEST(V10_Mul, Basic) {
  double a[] = {2, 3, 4};
  EXPECT_DOUBLE_EQ(multiply_array(a, 3), 24.0);
}
TEST(V10_Mul, Single) {
  double a[] = {7};
  EXPECT_DOUBLE_EQ(multiply_array(a, 1), 7.0);
}
TEST(V10_Mul, WithOne) {
  double a[] = {5, 1, 3};
  EXPECT_DOUBLE_EQ(multiply_array(a, 3), 15.0);
}
TEST(V10_Mul, WithZero) {
  double a[] = {5, 0, 3};
  EXPECT_DOUBLE_EQ(multiply_array(a, 3), 0.0);
}

/* --- Задача 4: swap_via_sum --- */
TEST(V10_SwapSum, Basic) {
  int a = 10, b = 20;
  swap_via_sum(&a, &b);
  EXPECT_EQ(a, 20);
  EXPECT_EQ(b, 10);
}
TEST(V10_SwapSum, Neg) {
  int a = -5, b = 3;
  swap_via_sum(&a, &b);
  EXPECT_EQ(a, 3);
  EXPECT_EQ(b, -5);
}
TEST(V10_SwapSum, Same) {
  int a = 7, b = 7;
  swap_via_sum(&a, &b);
  EXPECT_EQ(a, 7);
  EXPECT_EQ(b, 7);
}

/* --- Задача 5: compose --- */
static double dbl10(double x) { return x * 2.0; }
static double neg10(double x) { return -x; }

TEST(V10_Compose, BothFuncs) {
  double a[] = {1, 2, 3};
  compose(a, 3, dbl10, neg10);
  EXPECT_DOUBLE_EQ(a[0], -2);
  EXPECT_DOUBLE_EQ(a[1], -4);
  EXPECT_DOUBLE_EQ(a[2], -6);
}
TEST(V10_Compose, NullG) {
  double a[] = {3, 4};
  compose(a, 2, dbl10, nullptr);
  EXPECT_DOUBLE_EQ(a[0], 6);
  EXPECT_DOUBLE_EQ(a[1], 8);
}
TEST(V10_Compose, NullF) {
  double a[] = {3, 4};
  compose(a, 2, nullptr, neg10);
  EXPECT_DOUBLE_EQ(a[0], -3);
  EXPECT_DOUBLE_EQ(a[1], -4);
}
TEST(V10_Compose, BothNull) {
  double a[] = {5, 6};
  compose(a, 2, nullptr, nullptr);
  EXPECT_DOUBLE_EQ(a[0], 5);
  EXPECT_DOUBLE_EQ(a[1], 6);
}

/* --- Задача 6: Dispatcher / dispatch --- */
static double positive_select(double x) { return x; }
static double abs10(double x) { return x < 0 ? -x : x; }

TEST(V10_Dispatch, Positive) {
  Dispatcher d;
  std::strncpy(d.name, "abs", 32);
  d.select = positive_select;
  d.on_pos = abs10;
  d.on_neg = neg10;
  EXPECT_DOUBLE_EQ(dispatch(&d, 5.0), 5.0);  // select(5)>0 -> abs10(5)=5
  EXPECT_DOUBLE_EQ(dispatch(&d, -3.0), 3.0); // select(-3)<=0 -> neg10(-3)=3
}
TEST(V10_Dispatch, NullSelect) {
  Dispatcher d;
  std::strncpy(d.name, "neg", 32);
  d.select = nullptr;
  d.on_pos = abs10;
  d.on_neg = neg10;
  EXPECT_DOUBLE_EQ(dispatch(&d, 4.0), -4.0); // select==NULL -> on_neg(4)=-4
}
TEST(V10_Dispatch, NullHandler) {
  Dispatcher d;
  std::strncpy(d.name, "pass", 32);
  d.select = positive_select;
  d.on_pos = nullptr;
  d.on_neg = nullptr;
  EXPECT_DOUBLE_EQ(dispatch(&d, 3.0), 3.0);   // on_pos==NULL -> return x
  EXPECT_DOUBLE_EQ(dispatch(&d, -2.0), -2.0); // on_neg==NULL -> return x
}
