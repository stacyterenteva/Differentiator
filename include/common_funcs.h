#ifndef COMMON_FUNCS_H
#define COMMON_FUNCS_H

#include <math.h>
#include <stdio.h>
#include <assert.h>

const int SLEEP_TIME_FOR_SLOW_PRINT = 40;
const int MAX_STRLEN = 100;

bool is_equal(double a, double b);
long long int factorial(int n);

int read_phrase(char* string, FILE* file);
void clean_buf();
void slow_print(const char string[]);
void getline(char* string, unsigned int max_len);

#endif /* COMMON_FUNCS_H */
