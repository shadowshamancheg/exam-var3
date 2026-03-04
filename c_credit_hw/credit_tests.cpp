/**
 * @file credit_tests.cpp
 * @brief Google Test тесты для зачёта по С
 *
 * Каждый тест проверяет конкретное требование.
 * Все тесты ДОЛЖНЫ проходить при правильной реализации.
 */

#include <cmath>
#include <cstring>
#include <gtest/gtest.h>

extern "C" {
#include "credit.h"
}

/* =======================================================================
 * Задача 1 — my_strlen
 * ======================================================================= */

TEST(CreditStrlen, EmptyString) { EXPECT_EQ(my_strlen(""), (size_t)0); }

TEST(CreditStrlen, SingleChar) { EXPECT_EQ(my_strlen("A"), (size_t)1); }

TEST(CreditStrlen, NormalString) { EXPECT_EQ(my_strlen("hello"), (size_t)5); }

TEST(CreditStrlen, LongerString) {
  EXPECT_EQ(my_strlen("Hello, World!"), (size_t)13);
}

/* =======================================================================
 * Задача 2 — my_strrev
 * ======================================================================= */

TEST(CreditStrrev, OddLength) {
  char s[] = "abcde";
  my_strrev(s);
  EXPECT_STREQ(s, "edcba");
}

TEST(CreditStrrev, EvenLength) {
  char s[] = "abcd";
  my_strrev(s);
  EXPECT_STREQ(s, "dcba");
}

TEST(CreditStrrev, SingleChar) {
  char s[] = "x";
  my_strrev(s);
  EXPECT_STREQ(s, "x");
}

TEST(CreditStrrev, EmptyString) {
  char s[] = "";
  my_strrev(s);
  EXPECT_STREQ(s, "");
}

/* =======================================================================
 * Задача 3 — find_max
 * ======================================================================= */

TEST(CreditFindMax, AllPositive) {
  double arr[] = {1.0, 5.5, 3.2, 2.1};
  EXPECT_DOUBLE_EQ(find_max(arr, 4), 5.5);
}

TEST(CreditFindMax, AllNegative) {
  double arr[] = {-3.0, -1.5, -7.0};
  EXPECT_DOUBLE_EQ(find_max(arr, 3), -1.5);
}

TEST(CreditFindMax, SingleElement) {
  double arr[] = {42.0};
  EXPECT_DOUBLE_EQ(find_max(arr, 1), 42.0);
}

TEST(CreditFindMax, MaxIsFirst) {
  double arr[] = {100.0, 1.0, 2.0};
  EXPECT_DOUBLE_EQ(find_max(arr, 3), 100.0);
}

/* =======================================================================
 * Задача 4 — swap_int
 * ======================================================================= */

TEST(CreditSwapInt, PositiveNumbers) {
  int a = 10, b = 20;
  swap_int(&a, &b);
  EXPECT_EQ(a, 20);
  EXPECT_EQ(b, 10);
}

TEST(CreditSwapInt, NegativeAndPositive) {
  int a = -5, b = 42;
  swap_int(&a, &b);
  EXPECT_EQ(a, 42);
  EXPECT_EQ(b, -5);
}

TEST(CreditSwapInt, SameValues) {
  int a = 7, b = 7;
  swap_int(&a, &b);
  EXPECT_EQ(a, 7);
  EXPECT_EQ(b, 7);
}

/* =======================================================================
 * Задача 5 — apply_to_array (указатель на функцию)
 * ======================================================================= */

static double double_value(double x) { return x * 2.0; }
static double negate_value(double x) { return -x; }
static double square_value(double x) { return x * x; }

/* =======================================================================
 * Задача 6 — MathOp / execute_op (структура + указатель на функцию)
 * ======================================================================= */

static double op_add(double a, double b) { return a + b; }
static double op_mul(double a, double b) { return a * b; }
static double op_sub(double a, double b) { return a - b; }

TEST(CreditMathOp, AddOperation) {
  MathOp m;
  std::strncpy(m.name, "add", sizeof(m.name));
  m.op = op_add;
  m.result = 0.0;
  double r = execute_op(&m, 3.0, 4.0);
  EXPECT_DOUBLE_EQ(r, 7.0);        /* возвращаемое значение */
  EXPECT_DOUBLE_EQ(m.result, 7.0); /* сохранено в структуре */
}

TEST(CreditMathOp, MultiplyOperation) {
  MathOp m;
  std::strncpy(m.name, "mul", sizeof(m.name));
  m.op = op_mul;
  m.result = 0.0;
  double r = execute_op(&m, 5.0, 6.0);
  EXPECT_DOUBLE_EQ(r, 30.0);
  EXPECT_DOUBLE_EQ(m.result, 30.0);
}

TEST(CreditMathOp, SubtractOperation) {
  MathOp m;
  std::strncpy(m.name, "sub", sizeof(m.name));
  m.op = op_sub;
  m.result = 0.0;
  double r = execute_op(&m, 10.0, 3.0);
  EXPECT_DOUBLE_EQ(r, 7.0);
  EXPECT_DOUBLE_EQ(m.result, 7.0);
}

TEST(CreditMathOp, NullFunctionPointer) {
  MathOp m;
  std::strncpy(m.name, "null", sizeof(m.name));
  m.op = nullptr; /* NULL указатель — должна вернуть 0.0 */
  m.result = 0.0;
  double r = execute_op(&m, 1.0, 2.0);
  EXPECT_DOUBLE_EQ(r, 0.0);
}

TEST(CreditApply, DoubleEachElement) {
  double arr[] = {1.0, 2.0, 3.0};
  apply_to_array(arr, 3, double_value);
  EXPECT_DOUBLE_EQ(arr[0], 2.0);
  EXPECT_DOUBLE_EQ(arr[1], 4.0);
  EXPECT_DOUBLE_EQ(arr[2], 6.0);
}

TEST(CreditApply, NegateEachElement) {
  double arr[] = {1.0, -2.0, 3.0};
  apply_to_array(arr, 3, negate_value);
  EXPECT_DOUBLE_EQ(arr[0], -1.0);
  EXPECT_DOUBLE_EQ(arr[1], 2.0);
  EXPECT_DOUBLE_EQ(arr[2], -3.0);
}

TEST(CreditApply, SquareEachElement) {
  double arr[] = {2.0, 3.0, 4.0};
  apply_to_array(arr, 3, square_value);
  EXPECT_DOUBLE_EQ(arr[0], 4.0);
  EXPECT_DOUBLE_EQ(arr[1], 9.0);
  EXPECT_DOUBLE_EQ(arr[2], 16.0);
}
