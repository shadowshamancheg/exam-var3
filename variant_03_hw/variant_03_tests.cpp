/**
 * @file variant_03_tests.cpp
 * @brief Тесты для Варианта 03
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_03.h"
}

/* --- Задача 1: my_strcmp --- */
TEST(V03_Strcmp, Equal) { EXPECT_EQ(my_strcmp("abc", "abc"), 0); }
TEST(V03_Strcmp, LessA) { EXPECT_LT(my_strcmp("abc", "abd"), 0); }
TEST(V03_Strcmp, GreaterA) { EXPECT_GT(my_strcmp("abd", "abc"), 0); }
TEST(V03_Strcmp, EmptyBoth) { EXPECT_EQ(my_strcmp("", ""), 0); }
TEST(V03_Strcmp, ShorterA) { EXPECT_LT(my_strcmp("ab", "abc"), 0); }

/* --- Задача 2: str_to_lower --- */
TEST(V03_ToLower, Basic) {
  char s[] = "HELLO";
  str_to_lower(s);
  EXPECT_STREQ(s, "hello");
}
TEST(V03_ToLower, Mixed) {
  char s[] = "HeLLo";
  str_to_lower(s);
  EXPECT_STREQ(s, "hello");
}
TEST(V03_ToLower, Digits) {
  char s[] = "ABC123";
  str_to_lower(s);
  EXPECT_STREQ(s, "abc123");
}
TEST(V03_ToLower, Empty) {
  char s[] = "";
  str_to_lower(s);
  EXPECT_STREQ(s, "");
}

/* --- Задача 3: compute_avg --- */
TEST(V03_Avg, Basic) {
  double a[] = {1, 2, 3};
  EXPECT_DOUBLE_EQ(compute_avg(a, 3), 2.0);
}
TEST(V03_Avg, Single) {
  double a[] = {5};
  EXPECT_DOUBLE_EQ(compute_avg(a, 1), 5.0);
}
TEST(V03_Avg, WithNeg) {
  double a[] = {-2, 2};
  EXPECT_DOUBLE_EQ(compute_avg(a, 2), 0.0);
}

/* --- Задача 4: swap_chars --- */
TEST(V03_SwapChars, Basic) {
  char a = 'x', b = 'y';
  swap_chars(&a, &b);
  EXPECT_EQ(a, 'y');
  EXPECT_EQ(b, 'x');
}
TEST(V03_SwapChars, Same) {
  char a = 'z', b = 'z';
  swap_chars(&a, &b);
  EXPECT_EQ(a, 'z');
  EXPECT_EQ(b, 'z');
}

/* --- Задача 5: find_first_if --- */
static int is_pos(double x) { return x > 0; }
static int gt_ten(double x) { return x > 10.0; }

TEST(V03_FindFirst, First) {
  double a[] = {-1, 2, -3};
  EXPECT_EQ(find_first_if(a, 3, is_pos), 1);
}
TEST(V03_FindFirst, None) {
  double a[] = {-1, -2, -3};
  EXPECT_EQ(find_first_if(a, 3, is_pos), -1);
}
TEST(V03_FindFirst, AtZero) {
  double a[] = {5, 1, 2};
  EXPECT_EQ(find_first_if(a, 3, is_pos), 0);
}
TEST(V03_FindFirst, GtTen) {
  double a[] = {3, 15, 7};
  EXPECT_EQ(find_first_if(a, 3, gt_ten), 1);
}

/* --- Задача 6: StrOp / apply_str_op --- */
static void to_up(char *s) {
  for (int i = 0; s[i]; i++)
    if (s[i] >= 'a' && s[i] <= 'z')
      s[i] -= 32;
}

TEST(V03_StrOp, AppliesOp) {
  StrOp op;
  std::strncpy(op.name, "upper", 32);
  op.op = to_up;
  op.applied_count = 0;
  char buf[] = "hello";
  apply_str_op(&op, buf);
  EXPECT_STREQ(buf, "HELLO");
  EXPECT_EQ(op.applied_count, 1);
}
TEST(V03_StrOp, CountIncrement) {
  StrOp op;
  std::strncpy(op.name, "upper", 32);
  op.op = to_up;
  op.applied_count = 0;
  char b1[] = "a";
  char b2[] = "b";
  apply_str_op(&op, b1);
  apply_str_op(&op, b2);
  EXPECT_EQ(op.applied_count, 2);
}
TEST(V03_StrOp, NullOp) {
  StrOp op;
  std::strncpy(op.name, "null", 32);
  op.op = nullptr;
  op.applied_count = 0;
  char buf[] = "hello";
  apply_str_op(&op, buf);
  EXPECT_STREQ(buf, "hello");
}
