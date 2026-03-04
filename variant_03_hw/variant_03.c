/**
 * @file variant_03.c
 * @brief Вариант 03 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_03.h"

int my_strcmp(const char *a, const char *b) {
  (void)a;
  (void)b;
  return 0;
}

void str_to_lower(char *s) { (void)s; }

double compute_avg(const double *arr, int n) {
  (void)arr;
  (void)n;
  return 0.0;
}

void swap_chars(char *a, char *b) {
  (void)a;
  (void)b;
}

int find_first_if(const double *arr, int n, int (*pred)(double)) {
  (void)arr;
  (void)n;
  (void)pred;
  return -1;
}

void apply_str_op(StrOp *s, char *buf) {
  (void)s;
  (void)buf;
}
