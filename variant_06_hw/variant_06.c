/**
 * @file variant_06.c
 * @brief Вариант 06 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_06.h"

int str_find_char(const char *s, char c) {
  (void)s;
  (void)c;
  return -1;
}

void str_fill(char *dst, char c, int n) {
  (void)dst;
  (void)c;
  (void)n;
}

void clamp_array(double *arr, int n, double lo, double hi) {
  (void)arr;
  (void)n;
  (void)lo;
  (void)hi;
}

void increment_via_ptr(double *x, double delta) {
  (void)x;
  (void)delta;
}

void map_indexed(double *arr, int n, double (*func)(double, int)) {
  (void)arr;
  (void)n;
  (void)func;
}

double counted_apply(Counter *c, double x) {
  (void)c;
  (void)x;
  return 0.0;
}
