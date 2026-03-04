/**
 * @file variant_08.c
 * @brief Вариант 08 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_08.h"

int str_count_words(const char *s) {
  (void)s;
  return 0;
}

void str_replace_char(char *s, char old_ch, char new_ch) {
  (void)s;
  (void)old_ch;
  (void)new_ch;
}

double compute_variance(const double *arr, int n) {
  (void)arr;
  (void)n;
  return 0.0;
}

void swap_float(float *a, float *b) {
  (void)a;
  (void)b;
}

void partition_count(const double *arr, int n, int (*pred)(double),
                     int *pos_count, int *neg_count) {
  (void)arr;
  (void)n;
  (void)pred;
  if (pos_count)
    *pos_count = 0;
  if (neg_count)
    *neg_count = 0;
}

void format_all(Formatter *f, double *arr, int n) {
  (void)f;
  (void)arr;
  (void)n;
}
