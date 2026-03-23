#include "types.h"
#include <stdio.h>
#include <stdlib.h>

// Функции для int
static void add_int(const void *a, const void *b, void *result)
{
    const int *pa = (const int *)a;
    const int *pb = (const int *)b;
    int *presult = (int *)result;
    *presult = *pa + *pb;
}

static void multiply_int(const void *a, const void *b, void *result)
{
    const int *pa = (const int *)a;
    const int *pb = (const int *)b;
    int *presult = (int *)result;
    *presult = *pa * *pb;
}

static void copy_int(void *dest, const void *src)
{
    int *pdest = (int *)dest;
    const int *psrc = (const int *)src;
    *pdest = *psrc;
}

static void print_int(const void *elem)
{
    const int *p = (const int *)elem;
    printf("%d", *p);
}

static void scan_int(void *elem)
{
    int *p = (int *)elem;
    scanf("%d", p);
}

// Функции для double
static void add_double(const void *a, const void *b, void *result)
{
    const double *pa = (const double *)a;
    const double *pb = (const double *)b;
    double *presult = (double *)result;
    *presult = *pa + *pb;
}

static void multiply_double(const void *a, const void *b, void *result)
{
    const double *pa = (const double *)a;
    const double *pb = (const double *)b;
    double *presult = (double *)result;
    *presult = *pa * *pb;
}

static void copy_double(void *dest, const void *src)
{
    double *pdest = (double *)dest;
    const double *psrc = (const double *)src;
    *pdest = *psrc;
}

static void print_double(const void *elem)
{
    const double *p = (const double *)elem;
    printf("%.2f", *p);
}

static void scan_double(void *elem)
{
    double *p = (double *)elem;
    scanf("%lf", p);
}

// Функции для Complex
static void add_complex(const void *a, const void *b, void *result)
{
    const Complex *ca = (const Complex *)a;
    const Complex *cb = (const Complex *)b;
    Complex *cres = (Complex *)result;
    cres->real = ca->real + cb->real;
    cres->imag = ca->imag + cb->imag;
}

static void multiply_complex(const void *a, const void *b, void *result)
{
    const Complex *ca = (const Complex *)a;
    const Complex *cb = (const Complex *)b;
    Complex *cres = (Complex *)result;
    cres->real = ca->real * cb->real - ca->imag * cb->imag;
    cres->imag = ca->real * cb->imag + ca->imag * cb->real;
}

static void copy_complex(void *dest, const void *src)
{
    Complex *pdest = (Complex *)dest;
    const Complex *psrc = (const Complex *)src;
    *pdest = *psrc;
}

static void print_complex(const void *elem)
{
    const Complex *c = (const Complex *)elem;
    if (c->imag >= 0)
        printf("%.2f + %.2fi", c->real, c->imag);
    else
        printf("%.2f - %.2fi", c->real, -c->imag);
}

static void scan_complex(void *elem)
{
    Complex *c = (Complex *)elem;
    printf("Введите действительную часть: ");
    scanf("%lf", &c->real);
    printf("Введите мнимую часть: ");
    scanf("%lf", &c->imag);
}

static const FieldInfo INT_FIELD_INFO = {
    .size = sizeof(int),
    .add = add_int,
    .multiply = multiply_int,
    .copy = copy_int,
    .print = print_int,
    .scan = scan_int,
    .free = NULL};

static const FieldInfo DOUBLE_FIELD_INFO = {
    .size = sizeof(double),
    .add = add_double,
    .multiply = multiply_double,
    .copy = copy_double,
    .print = print_double,
    .scan = scan_double,
    .free = NULL};

static const FieldInfo COMPLEX_FIELD_INFO = {
    .size = sizeof(Complex),
    .add = add_complex,
    .multiply = multiply_complex,
    .copy = copy_complex,
    .print = print_complex,
    .scan = scan_complex,
    .free = NULL};

// Функции-геттеры
const FieldInfo *getIntFieldInfo(void)
{
    return &INT_FIELD_INFO;
}

const FieldInfo *getDoubleFieldInfo(void)
{
    return &DOUBLE_FIELD_INFO;
}

const FieldInfo *getComplexFieldInfo(void)
{
    return &COMPLEX_FIELD_INFO;
}
