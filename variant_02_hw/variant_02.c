/**
 * @file variant_02.c
 * @brief Вариант 02 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_02.h"

char *my_strcat(char *dst, const char *src) {
  (void)dst;
  (void)src;
  return dst;
}

void str_to_upper(char *s) { (void)s; }

double compute_sum(const double *arr, int n) {
  (void)arr;
  (void)n;
  return 0.0;
}

void negate_int(int *x) { (void)x; }

void transform_array(double *arr, int n, double (*func)(double)) {
  (void)arr;
  (void)n;
  (void)func;
}

double run_op(UnaryOp *u, double x) {
  (void)u;
  (void)x;
  return 0.0;
}
