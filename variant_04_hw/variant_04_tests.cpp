/**
 * @file variant_04_tests.cpp
 * @brief Тесты для Варианта 04
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_04.h"
}

/* --- Задача 1: str_is_palindrome --- */
TEST(V04_Palindrome, Yes) { EXPECT_EQ(str_is_palindrome("racecar"), 1); }
TEST(V04_Palindrome, No) { EXPECT_EQ(str_is_palindrome("hello"), 0); }
TEST(V04_Palindrome, Empty) { EXPECT_EQ(str_is_palindrome(""), 1); }
TEST(V04_Palindrome, One) { EXPECT_EQ(str_is_palindrome("a"), 1); }
TEST(V04_Palindrome, Even) { EXPECT_EQ(str_is_palindrome("abba"), 1); }

/* --- Задача 2: str_count_vowels --- */
TEST(V04_Vowels, Basic) { EXPECT_EQ(str_count_vowels("hello world"), 3); }
TEST(V04_Vowels, AllVowels) { EXPECT_EQ(str_count_vowels("aeiou"), 5); }
TEST(V04_Vowels, None) { EXPECT_EQ(str_count_vowels("xyz"), 0); }
TEST(V04_Vowels, Upper) { EXPECT_EQ(str_count_vowels("AEIOU"), 5); }

/* --- Задача 3: dot_product --- */
TEST(V04_Dot, Basic) {
  double a[] = {1, 2, 3}, b[] = {4, 5, 6};
  EXPECT_DOUBLE_EQ(dot_product(a, b, 3), 32.0);
}
TEST(V04_Dot, Orthogonal) {
  double a[] = {1, 0}, b[] = {0, 1};
  EXPECT_DOUBLE_EQ(dot_product(a, b, 2), 0.0);
}
TEST(V04_Dot, Single) {
  double a[] = {3}, b[] = {4};
  EXPECT_DOUBLE_EQ(dot_product(a, b, 1), 12.0);
}

/* --- Задача 4: abs_via_ptr --- */
TEST(V04_Abs, Neg) {
  double x = -5.0;
  abs_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, 5.0);
}
TEST(V04_Abs, Pos) {
  double x = 3.0;
  abs_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, 3.0);
}
TEST(V04_Abs, Zero) {
  double x = 0.0;
  abs_via_ptr(&x);
  EXPECT_DOUBLE_EQ(x, 0.0);
}

/* --- Задача 5: apply_pair --- */
static double add2(double a, double b) { return a + b; }
static double mul2(double a, double b) { return a * b; }

TEST(V04_ApplyPair, Add) {
  double a[] = {1, 2}, b[] = {3, 4}, dst[2];
  apply_pair(a, b, dst, 2, add2);
  EXPECT_DOUBLE_EQ(dst[0], 4);
  EXPECT_DOUBLE_EQ(dst[1], 6);
}
TEST(V04_ApplyPair, Mul) {
  double a[] = {2, 3}, b[] = {5, 6}, dst[2];
  apply_pair(a, b, dst, 2, mul2);
  EXPECT_DOUBLE_EQ(dst[0], 10);
  EXPECT_DOUBLE_EQ(dst[1], 18);
}

/* --- Задача 6: BinaryOp / eval_op --- */
TEST(V04_BinaryOp, Add) {
  BinaryOp op;
  std::strncpy(op.name, "add", 32);
  op.op = add2;
  op.call_count = 0;
  EXPECT_DOUBLE_EQ(eval_op(&op, 3, 4), 7.0);
  EXPECT_EQ(op.call_count, 1);
  eval_op(&op, 1, 2);
  EXPECT_EQ(op.call_count, 2);
}
TEST(V04_BinaryOp, NullOp) {
  BinaryOp op;
  std::strncpy(op.name, "null", 32);
  op.op = nullptr;
  op.call_count = 0;
  EXPECT_DOUBLE_EQ(eval_op(&op, 5, 6), 0.0);
  EXPECT_EQ(op.call_count, 0);
}
