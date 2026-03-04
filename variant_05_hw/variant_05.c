/**
 * @file variant_05.c
 * @brief Вариант 05 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_05.h"

void str_trim_right(char *s) { (void)s; }

int str_starts_with(const char *s, const char *prefix) {
  (void)s;
  (void)prefix;
  return 0;
}

double array_norm_sq(const double *arr, int n) {
  (void)arr;
  (void)n;
  return 0.0;
}

void scale_via_ptr(double *x, double k) {
  (void)x;
  (void)k;
}

double reduce(const double *arr, int n, double init,
              double (*func)(double, double)) {
  (void)arr;
  (void)n;
  (void)func;
  return init;
}

int count_filtered(Filter *f, const double *arr, int n) {
  (void)f;
  (void)arr;
  (void)n;
  return 0;
}
