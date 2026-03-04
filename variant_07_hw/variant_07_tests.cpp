/**
 * @file variant_07_tests.cpp
 * @brief Тесты для Варианта 07
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_07.h"
}

/* --- Задача 1: str_ends_with --- */
TEST(V07_EndsWith, Yes) { EXPECT_EQ(str_ends_with("foobar", "bar"), 1); }
TEST(V07_EndsWith, No) { EXPECT_EQ(str_ends_with("foobar", "foo"), 0); }
TEST(V07_EndsWith, Empty) { EXPECT_EQ(str_ends_with("hello", ""), 1); }
TEST(V07_EndsWith, Same) { EXPECT_EQ(str_ends_with("abc", "abc"), 1); }
TEST(V07_EndsWith, Longer) { EXPECT_EQ(str_ends_with("ab", "xab"), 0); }

/* --- Задача 2: str_remove_spaces --- */
TEST(V07_RemSpaces, Basic) {
  char s[] = "h e l l o";
  str_remove_spaces(s);
  EXPECT_STREQ(s, "hello");
}
TEST(V07_RemSpaces, Leading) {
  char s[] = "  hi";
  str_remove_spaces(s);
  EXPECT_STREQ(s, "hi");
}
TEST(V07_RemSpaces, None) {
  char s[] = "abc";
  str_remove_spaces(s);
  EXPECT_STREQ(s, "abc");
}
TEST(V07_RemSpaces, All) {
  char s[] = "   ";
  str_remove_spaces(s);
  EXPECT_STREQ(s, "");
}

/* --- Задача 3: scale_array --- */
TEST(V07_Scale, ByTwo) {
  double a[] = {1, 2, 3};
  scale_array(a, 3, 2.0);
  EXPECT_DOUBLE_EQ(a[0], 2);
  EXPECT_DOUBLE_EQ(a[1], 4);
  EXPECT_DOUBLE_EQ(a[2], 6);
}
TEST(V07_Scale, ByZero) {
  double a[] = {1, 2, 3};
  scale_array(a, 3, 0.0);
  EXPECT_DOUBLE_EQ(a[0], 0);
  EXPECT_DOUBLE_EQ(a[1], 0);
  EXPECT_DOUBLE_EQ(a[2], 0);
}

/* --- Задача 4: copy_via_ptr --- */
TEST(V07_Copy, Basic) {
  double src = 42.0, dst = 0.0;
  copy_via_ptr(&dst, &src);
  EXPECT_DOUBLE_EQ(dst, 42.0);
}
TEST(V07_Copy, Neg) {
  double src = -7.5, dst = 1.0;
  copy_via_ptr(&dst, &src);
  EXPECT_DOUBLE_EQ(dst, -7.5);
}

/* --- Задача 5: zip_with --- */
static double sub_z(double a, double b) { return a - b; }
static double mul_z(double a, double b) { return a * b; }

TEST(V07_Zip, Sub) {
  double a[] = {5, 8}, b[] = {2, 3}, dst[2];
  zip_with(a, b, dst, 2, sub_z);
  EXPECT_DOUBLE_EQ(dst[0], 3);
  EXPECT_DOUBLE_EQ(dst[1], 5);
}
TEST(V07_Zip, Mul) {
  double a[] = {2, 3}, b[] = {4, 5}, dst[2];
  zip_with(a, b, dst, 2, mul_z);
  EXPECT_DOUBLE_EQ(dst[0], 8);
  EXPECT_DOUBLE_EQ(dst[1], 15);
}

/* --- Задача 6: Aggregator / aggregate --- */
static double add_ag(double acc, double x) { return acc + x; }

TEST(V07_Aggr, Sum) {
  Aggregator ag;
  std::strncpy(ag.name, "sum", 32);
  ag.op = add_ag;
  ag.accumulator = 0.0;
  double arr[] = {1, 2, 3, 4};
  double r = aggregate(&ag, arr, 4);
  EXPECT_DOUBLE_EQ(r, 10.0);
  EXPECT_DOUBLE_EQ(ag.accumulator, 10.0);
}
TEST(V07_Aggr, NullOp) {
  Aggregator ag;
  std::strncpy(ag.name, "null", 32);
  ag.op = nullptr;
  ag.accumulator = 5.0;
  double arr[] = {1, 2};
  double r = aggregate(&ag, arr, 2);
  EXPECT_DOUBLE_EQ(r, 5.0);
}
