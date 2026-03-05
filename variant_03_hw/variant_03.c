/**
 * @file variant_03.c
 * @brief Вариант 03 — заглушки. СТУДЕНТ: заполни тела функций.
 */
#include "variant_03.h"

int my_strcmp(const char *a, const char *b) {
  (void)a;
  (void)b;
   for(int i = 0; a[i]!='\0' || b[i]!='\0';i++){
  if(a[i]==b[i]) continue;
  if((a[i]-'0')>(b[i]-'0')){return 1;} else {return -1;}
  }
  return 0;
}

void str_to_lower(char *s) {
  for(int i = 0 ; s[i]!='\0';i++){
    if (s[i] >=65 && s[i]<=90){s[i]=s[i]+32;}
  }
 }

double compute_avg(const double *arr, int n) {
   if (n <= 0) return 0.0;
  
  double sum = 0.0;
  for (int i = 0; i < n; ++i) {
    sum += arr[i];
  }
  return sum / n;
}

void swap_chars(char *a, char *b) {
  char temp = *a;
  *a = *b;
  *b = temp;
}

int find_first_if(const double *arr, int n, int (*pred)(double)) {
  for (int i = 0; i<n; i++){
    if (pred(arr[i])!=0){
      return i;
    }
  }
  return -1;
}

void apply_str_op(StrOp *s, char *buf) {
  if (s != NULL && s -> op != NULL){
    s -> op(buf);
    s -> applied_count++;
  }
}
