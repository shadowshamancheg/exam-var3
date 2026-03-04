/**
 * @file variant_02_tests.cpp
 * @brief Тесты для Варианта 02
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_02.h"
}

/* --- Задача 1: my_strcat --- */
TEST(V02_Strcat, Basic) {
  char b[16] = "Hello, ";
  EXPECT_STREQ(my_strcat(b, "World"), "Hello, World");
}
TEST(V02_Strcat, EmptySrc) {
  char b[8] = "abc";
  EXPECT_STREQ(my_strcat(b, ""), "abc");
}
TEST(V02_Strcat, EmptyDst) {
  char b[8] = "";
  EXPECT_STREQ(my_strcat(b, "xyz"), "xyz");
}
TEST(V02_Strcat, RetPtr) {
  char b[16] = "a";
  EXPECT_EQ(my_strcat(b, "b"), b);
}

/* --- Задача 2: str_to_upper --- */
TEST(V02_ToUpper, Basic) {
  char s[] = "hello";
  str_to_upper(s);
  EXPECT_STREQ(s, "HELLO");
}
TEST(V02_ToUpper, Mixed) {
  char s[] = "hElLo";
  str_to_upper(s);
  EXPECT_STREQ(s, "HELLO");
}
TEST(V02_ToUpper, Digits) {
  char s[] = "abc123";
  str_to_upper(s);
  EXPECT_STREQ(s, "ABC123");
}
TEST(V02_ToUpper, Empty) {
  char s[] = "";
  str_to_upper(s);
  EXPECT_STREQ(s, "");
}

/* --- Задача 3: compute_sum --- */
TEST(V02_Sum, Basic) {
  double a[] = {1, 2, 3};
  EXPECT_DOUBLE_EQ(compute_sum(a, 3), 6.0);
}
TEST(V02_Sum, Single) {
  double a[] = {42};
  EXPECT_DOUBLE_EQ(compute_sum(a, 1), 42.0);
}
TEST(V02_Sum, WithNeg) {
  double a[] = {5, -3, 2};
  EXPECT_DOUBLE_EQ(compute_sum(a, 3), 4.0);
}
TEST(V02_Sum, AllZero) {
  double a[] = {0, 0, 0};
  EXPECT_DOUBLE_EQ(compute_sum(a, 3), 0.0);
}

/* --- Задача 4: negate_int --- */
TEST(V02_Negate, Pos) {
  int x = 5;
  negate_int(&x);
  EXPECT_EQ(x, -5);
}
TEST(V02_Negate, Neg) {
  int x = -3;
  negate_int(&x);
  EXPECT_EQ(x, 3);
}
TEST(V02_Negate, Zero) {
  int x = 0;
  negate_int(&x);
  EXPECT_EQ(x, 0);
}

/* --- Задача 5: transform_array --- */
static double sq(double x) { return x * x; }
static double half(double x) { return x / 2.0; }

TEST(V02_Transform, Square) {
  double a[] = {2, 3, 4};
  transform_array(a, 3, sq);
  EXPECT_DOUBLE_EQ(a[0], 4);
  EXPECT_DOUBLE_EQ(a[1], 9);
  EXPECT_DOUBLE_EQ(a[2], 16);
}
TEST(V02_Transform, Half) {
  double a[] = {10, 20};
  transform_array(a, 2, half);
  EXPECT_DOUBLE_EQ(a[0], 5);
  EXPECT_DOUBLE_EQ(a[1], 10);
}

/* --- Задача 6: UnaryOp / run_op --- */
TEST(V02_UnaryOp, Basic) {
  UnaryOp u;
  std::strncpy(u.name, "sq", 32);
  u.op = sq;
  u.last_result = 0;
  double r = run_op(&u, 5.0);
  EXPECT_DOUBLE_EQ(r, 25.0);
  EXPECT_DOUBLE_EQ(u.last_result, 25.0);
}
TEST(V02_UnaryOp, Half) {
  UnaryOp u;
  std::strncpy(u.name, "half", 32);
  u.op = half;
  u.last_result = 0;
  run_op(&u, 8.0);
  EXPECT_DOUBLE_EQ(u.last_result, 4.0);
}
TEST(V02_UnaryOp, NullOp) {
  UnaryOp u;
  std::strncpy(u.name, "null", 32);
  u.op = nullptr;
  u.last_result = 99;
  EXPECT_DOUBLE_EQ(run_op(&u, 5.0), 0.0);
}
