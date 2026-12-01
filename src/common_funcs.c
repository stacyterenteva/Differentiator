#include "common_funcs.h"

const double EPS = 1e-9;

bool is_equal(double a, double b)
{
    return (fabs(a - b) < EPS);
}

void clean_buf()
{
    while (getchar() != '\n') {
        ;
    }
}

void slow_print(const char string[])
{
    assert(string);

    for (int i = 0; string[i] != '\0'; i++) {
        putchar(string[i]);
        //sleep(SLEEP_TIME_FOR_SLOW_PRINT);
    }
}

void getline(char* string, unsigned int max_len)
{
    assert(string);

    unsigned int i = 0;
    int c = '\0'; //NOTE Почему ворнинг и как происходит автоматическое изменение типа
    while (i < max_len && (c = getchar()) != EOF && c != '\n') {
        string[i] = (char)c;
        i++;
    }
}

int read_phrase(char* string, FILE* file)
{
    assert(string);
    assert(file);

    int ch = fgetc(file);
    if (ch != '<') {
        return 1;
    }

    ch = fgetc(file);
    for (int i = 0; i == MAX_STRLEN - 1 || ch != '>'; i++) {
        string[i] = (char) ch;
        ch = fgetc(file);
    }

    return 0;
}

long long int factorial(int n)
{
    if (n == 1) {
        return 1;
    }

    return n * factorial(n - 1);
}
