/**
 * @file variant_07.c
 * @brief Вариант 07 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_07.h"

int str_ends_with(const char *s, const char *suffix) {
  (void)s;
  (void)suffix;
  return 0;
}

void str_remove_spaces(char *s) { (void)s; }

void scale_array(double *arr, int n, double factor) {
  (void)arr;
  (void)n;
  (void)factor;
}

void copy_via_ptr(double *dst, const double *src) {
  (void)dst;
  (void)src;
}

void zip_with(const double *a, const double *b, double *dst, int n,
              double (*func)(double, double)) {
  (void)a;
  (void)b;
  (void)dst;
  (void)n;
  (void)func;
}

double aggregate(Aggregator *a, const double *arr, int n) {
  (void)arr;
  (void)n;
  return a ? a->accumulator : 0.0;
}
