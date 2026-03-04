/**
 * @file variant_01_tests.cpp
 * @brief Тесты для Варианта 01
 */
#include <cstring>
#include <gtest/gtest.h>
extern "C" {
#include "variant_01.h"
}

/* --- Задача 1: my_strcpy --- */
TEST(V01_Strcpy, Basic) {
  char b[16];
  EXPECT_STREQ(my_strcpy(b, "hello"), "hello");
}
TEST(V01_Strcpy, EmptySrc) {
  char b[4] = "xx";
  my_strcpy(b, "");
  EXPECT_STREQ(b, "");
}
TEST(V01_Strcpy, ReturnsPtr) {
  char b[8];
  EXPECT_EQ(my_strcpy(b, "ab"), b);
}

/* --- Задача 2: str_count_char --- */
TEST(V01_CountChar, None) { EXPECT_EQ(str_count_char("hello", 'z'), 0); }
TEST(V01_CountChar, One) { EXPECT_EQ(str_count_char("hello", 'h'), 1); }
TEST(V01_CountChar, Many) { EXPECT_EQ(str_count_char("banana", 'a'), 3); }
TEST(V01_CountChar, Empty) { EXPECT_EQ(str_count_char("", 'a'), 0); }

/* --- Задача 3: find_min --- */
TEST(V01_FindMin, Basic) {
  double a[] = {4, 1.5, 3};
  EXPECT_DOUBLE_EQ(find_min(a, 3), 1.5);
}
TEST(V01_FindMin, Single) {
  double a[] = {7};
  EXPECT_DOUBLE_EQ(find_min(a, 1), 7.0);
}
TEST(V01_FindMin, AllNeg) {
  double a[] = {-1, -5, -2};
  EXPECT_DOUBLE_EQ(find_min(a, 3), -5.0);
}
TEST(V01_FindMin, MinFirst) {
  double a[] = {-9, 1, 2};
  EXPECT_DOUBLE_EQ(find_min(a, 3), -9.0);
}

/* --- Задача 4: swap_double --- */
TEST(V01_SwapDouble, Basic) {
  double a = 1.5, b = 2.5;
  swap_double(&a, &b);
  EXPECT_DOUBLE_EQ(a, 2.5);
  EXPECT_DOUBLE_EQ(b, 1.5);
}
TEST(V01_SwapDouble, Neg) {
  double a = -3.0, b = 7.0;
  swap_double(&a, &b);
  EXPECT_DOUBLE_EQ(a, 7.0);
  EXPECT_DOUBLE_EQ(b, -3.0);
}
TEST(V01_SwapDouble, Equal) {
  double a = 5.0, b = 5.0;
  swap_double(&a, &b);
  EXPECT_DOUBLE_EQ(a, 5.0);
  EXPECT_DOUBLE_EQ(b, 5.0);
}

/* --- Задача 5: count_if --- */
static int is_positive(double x) { return x > 0 ? 1 : 0; }
static int is_even_int(double x) { return ((int)x % 2 == 0) ? 1 : 0; }

TEST(V01_CountIf, AllPos) {
  double a[] = {1, 2, 3};
  EXPECT_EQ(count_if(a, 3, is_positive), 3);
}
TEST(V01_CountIf, SomePos) {
  double a[] = {-1, 2, -3, 4};
  EXPECT_EQ(count_if(a, 4, is_positive), 2);
}
TEST(V01_CountIf, Even) {
  double a[] = {2, 3, 4, 5, 6};
  EXPECT_EQ(count_if(a, 5, is_even_int), 3);
}
TEST(V01_CountIf, None) {
  double a[] = {-1, -2, -3};
  EXPECT_EQ(count_if(a, 3, is_positive), 0);
}

/* --- Задача 6: Predicate / count_matches --- */
TEST(V01_Predicate, CountPos) {
  double arr[] = {1, -2, 3, -4, 5};
  Predicate p;
  std::strncpy(p.name, "pos", 32);
  p.check = is_positive;
  p.last_count = 0;
  int r = count_matches(&p, arr, 5);
  EXPECT_EQ(r, 3);
  EXPECT_EQ(p.last_count, 3);
}
TEST(V01_Predicate, NullCheck) {
  double arr[] = {1, 2, 3};
  Predicate p;
  std::strncpy(p.name, "null", 32);
  p.check = nullptr;
  p.last_count = 99;
  EXPECT_EQ(count_matches(&p, arr, 3), 0);
}
TEST(V01_Predicate, CountEven) {
  double arr[] = {2, 4, 6, 7, 9};
  Predicate p;
  std::strncpy(p.name, "even", 32);
  p.check = is_even_int;
  p.last_count = 0;
  count_matches(&p, arr, 5);
  EXPECT_EQ(p.last_count, 3);
}
