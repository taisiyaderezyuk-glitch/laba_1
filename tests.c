#include "vector.h"
#include "dynamic_array.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define EPS 1e-9

static int complex_equal(const Complex *a, const Complex *b)
{
    return fabs(a->real - b->real) < EPS && fabs(a->imag - b->imag) < EPS;
}
// Операции над типами
static void test_int(void)
{
    printf("  test_int: ");
    const FieldInfo *type = getIntFieldInfo();

    int a = 5, b = 3;
    int sum, product;

    type->add(&a, &b, &sum);
    assert(sum == 8);

    type->multiply(&a, &b, &product);
    assert(product == 15);

    printf("OK\n");
}

static void test_double(void)
{
    printf("  test_double: ");
    const FieldInfo *type = getDoubleFieldInfo();

    double a = 5.0, b = 3.0;
    double sum, product;

    type->add(&a, &b, &sum);
    assert(fabs(sum - 8.0) < EPS);

    type->multiply(&a, &b, &product);
    assert(fabs(product - 15.0) < EPS);

    printf("OK\n");
}

static void test_complex(void)
{
    printf("  test_complex: ");
    const FieldInfo *type = getComplexFieldInfo();

    Complex a = {5.0, 1.0};
    Complex b = {3.0, 2.0};
    Complex sum, product;

    type->add(&a, &b, &sum);
    assert(fabs(sum.real - 8.0) < EPS && fabs(sum.imag - 3.0) < EPS);

    type->multiply(&a, &b, &product);
    assert(fabs(product.real - 13.0) < EPS && fabs(product.imag - 13.0) < EPS);

    printf("OK\n");
}

//  Тесты DynamicArray
static void test_dynamic_array_int(void)
{
    printf("  test_dynamic_array_int: ");
    const FieldInfo *type = getIntFieldInfo();
    DynamicArray *arr = createDynamicArray(type, 2);

    assert(arr != NULL);
    assert(arr->size == 0);
    assert(arr->capacity == 2);

    int a = 10, b = 20, c = 30;
    pushBack(arr, &a);
    assert(arr->size == 1);
    assert(*(int *)getElementDynamic(arr, 0) == 10);

    pushBack(arr, &b);
    assert(arr->size == 2);
    assert(*(int *)getElementDynamic(arr, 1) == 20);

    pushBack(arr, &c);
    assert(arr->size == 3);
    assert(arr->capacity >= 3);
    assert(*(int *)getElementDynamic(arr, 2) == 30);

    deleteDynamicArray(arr);
    printf("OK\n");
}

// Тесты создания вектора
static void test_create_int(void)
{
    printf("  test_create_int: ");
    const FieldInfo *type = getIntFieldInfo();
    int length = 5;
    Vector *v = createVector(type, length);

    assert(v != NULL);
    assert(v->typeInfo == type);
    assert(v->length == length);
    assert(v->array != NULL);
    assert(getSize(v->array) == length);

    // Проверка инициализации нулями
    for (int i = 0; i < length; i++)
    {
        int *elem = (int *)getElement(v, i);
        assert(elem != NULL);
        assert(*elem == 0);
    }

    deleteVector(v);
    printf("OK\n");
}

static void test_create_double(void)
{
    printf("  test_create_double: ");
    const FieldInfo *type = getDoubleFieldInfo();
    int length = 5;
    Vector *v = createVector(type, length);

    assert(v != NULL);
    assert(v->typeInfo == type);
    assert(v->length == length);

    for (int i = 0; i < length; i++)
    {
        double *elem = (double *)getElement(v, i);
        assert(elem != NULL);
        assert(*elem > -EPS && *elem < EPS);
    }

    deleteVector(v);
    printf("OK\n");
}

static void test_create_complex(void)
{
    printf("  test_create_complex: ");
    const FieldInfo *type = getComplexFieldInfo();
    int length = 5;
    Vector *v = createVector(type, length);

    assert(v != NULL);
    assert(v->typeInfo == type);
    assert(v->length == length);

    for (int i = 0; i < length; i++)
    {
        Complex *elem = (Complex *)getElement(v, i);
        assert(elem != NULL);
        assert(fabs(elem->real) < EPS && fabs(elem->imag) < EPS);
    }

    deleteVector(v);
    printf("OK\n");
}

// Тесты setElement и getElement
static void test_set_get_int(void)
{
    printf("  test_set_get_int: ");
    const FieldInfo *type = getIntFieldInfo();
    Vector *v = createVector(type, 3);

    int val1 = 42, val2 = 100, val3 = 200;

    setElement(v, 0, &val1);
    setElement(v, 1, &val2);
    setElement(v, 2, &val3);

    assert(*(int *)getElement(v, 0) == val1);
    assert(*(int *)getElement(v, 1) == val2);
    assert(*(int *)getElement(v, 2) == val3);

    assert(getElement(v, -1) == NULL);
    assert(getElement(v, 3) == NULL);

    deleteVector(v);
    printf("OK\n");
}

// Тесты векторного сложения
static void test_vectoradd_int(void)
{
    printf("  test_vectoradd_int: ");
    const FieldInfo *type = getIntFieldInfo();
    Vector *a = createVector(type, 3);
    Vector *b = createVector(type, 3);

    int av[] = {1, 2, 3};
    int bv[] = {4, 5, 6};
    for (int i = 0; i < 3; i++)
    {
        setElement(a, i, &av[i]);
        setElement(b, i, &bv[i]);
    }

    Vector *sum = vectorAdd(a, b);
    assert(sum != NULL);
    assert(sum->length == 3);

    for (int i = 0; i < 3; i++)
    {
        int expected = av[i] + bv[i];
        int actual = *(int *)getElement(sum, i);
        assert(actual == expected);
    }

    deleteVector(a);
    deleteVector(b);
    deleteVector(sum);
    printf("OK\n");
}

static void test_vectoradd_double(void)
{
    printf("  test_vectoradd_double: ");
    const FieldInfo *type = getDoubleFieldInfo();
    Vector *a = createVector(type, 3);
    Vector *b = createVector(type, 3);

    double av[] = {1.1, 2.2, 3.3};
    double bv[] = {4.4, 5.5, 6.6};
    for (int i = 0; i < 3; i++)
    {
        setElement(a, i, &av[i]);
        setElement(b, i, &bv[i]);
    }

    Vector *sum = vectorAdd(a, b);
    assert(sum != NULL);
    assert(sum->length == 3);

    for (int i = 0; i < 3; i++)
    {
        double expected = av[i] + bv[i];
        double actual = *(double *)getElement(sum, i);
        assert(fabs(actual - expected) < EPS);
    }

    deleteVector(a);
    deleteVector(b);
    deleteVector(sum);
    printf("OK\n");
}

static void test_vectoradd_complex(void)
{
    printf("  test_vectoradd_complex: ");
    const FieldInfo *type = getComplexFieldInfo();
    Vector *a = createVector(type, 2);
    Vector *b = createVector(type, 2);

    Complex ca[] = {{1, 1}, {2, 2}};
    Complex cb[] = {{3, 3}, {4, 4}};
    setElement(a, 0, &ca[0]);
    setElement(a, 1, &ca[1]);
    setElement(b, 0, &cb[0]);
    setElement(b, 1, &cb[1]);

    Vector *sum = vectorAdd(a, b);
    assert(sum != NULL);
    assert(sum->length == 2);

    Complex *s0 = (Complex *)getElement(sum, 0);
    Complex *s1 = (Complex *)getElement(sum, 1);
    assert(fabs(s0->real - 4.0) < EPS && fabs(s0->imag - 4.0) < EPS);
    assert(fabs(s1->real - 6.0) < EPS && fabs(s1->imag - 6.0) < EPS);

    deleteVector(a);
    deleteVector(b);
    deleteVector(sum);
    printf("OK\n");
}

// Тесты скалярного произведения
static void test_scalar_int(void)
{
    printf("  test_scalar_int: ");
    const FieldInfo *type = getIntFieldInfo();
    Vector *a = createVector(type, 3);
    Vector *b = createVector(type, 3);

    int av[] = {1, 2, 3};
    int bv[] = {4, 5, 6};
    for (int i = 0; i < 3; i++)
    {
        setElement(a, i, &av[i]);
        setElement(b, i, &bv[i]);
    }

    int *sp = (int *)scalarProduct(a, b);
    assert(sp != NULL);
    assert(*sp == 1 * 4 + 2 * 5 + 3 * 6);
    free(sp);

    deleteVector(a);
    deleteVector(b);
    printf("OK\n");
}

static void test_scalar_double(void)
{
    printf("  test_scalar_double: ");
    const FieldInfo *type = getDoubleFieldInfo();
    Vector *a = createVector(type, 3);
    Vector *b = createVector(type, 3);

    double av[] = {1.1, 2.2, 3.3};
    double bv[] = {4.4, 5.5, 6.6};
    for (int i = 0; i < 3; i++)
    {
        setElement(a, i, &av[i]);
        setElement(b, i, &bv[i]);
    }

    double *sp = (double *)scalarProduct(a, b);
    assert(sp != NULL);
    double expected = 1.1 * 4.4 + 2.2 * 5.5 + 3.3 * 6.6;
    assert(fabs(*sp - expected) < EPS);
    free(sp);

    deleteVector(a);
    deleteVector(b);
    printf("OK\n");
}

static void test_scalar_complex(void)
{
    printf("  test_scalar_complex: ");
    const FieldInfo *type = getComplexFieldInfo();
    Vector *a = createVector(type, 2);
    Vector *b = createVector(type, 2);

    Complex ca[] = {{1, 1}, {2, 2}};
    Complex cb[] = {{3, 3}, {4, 4}};
    setElement(a, 0, &ca[0]);
    setElement(a, 1, &ca[1]);
    setElement(b, 0, &cb[0]);
    setElement(b, 1, &cb[1]);

    Complex *sp = (Complex *)scalarProduct(a, b);
    assert(sp != NULL);
    assert(fabs(sp->real - 0.0) < EPS && fabs(sp->imag - 22.0) < EPS);
    free(sp);

    deleteVector(a);
    deleteVector(b);
    printf("OK\n");
}

// Тесты ошибочных ситуаций
static void test_errors(void)
{
    printf("  test_errors:\n");

    const FieldInfo *intType = getIntFieldInfo();
    const FieldInfo *doubleType = getDoubleFieldInfo();

    // Попытка сложения векторов разных типов
    Vector *vi = createVector(intType, 1);
    Vector *vd = createVector(doubleType, 1);
    int ival = 1;
    double dval = 2.0;
    setElement(vi, 0, &ival);
    setElement(vd, 0, &dval);

    printf("    Попытка сложения разных типов (должна быть ошибка): ");
    Vector *sum = vectorAdd(vi, vd);
    assert(sum == NULL);
    printf("OK\n");

    // Попытка сложения векторов разной длины
    Vector *v1 = createVector(intType, 2);
    Vector *v2 = createVector(intType, 1);
    setElement(v1, 0, &ival);
    setElement(v1, 1, &ival);
    setElement(v2, 0, &ival);

    printf("    Попытка сложения разной длины (должна быть ошибка): ");
    sum = vectorAdd(v1, v2);
    assert(sum == NULL);
    printf("OK\n");

    // Попытка скалярного произведения пустых векторов
    Vector *empty1 = createVector(intType, 0);
    Vector *empty2 = createVector(intType, 0);
    printf("    Попытка скалярного произведения пустых векторов (должна быть ошибка): ");
    void *sp = scalarProduct(empty1, empty2);
    assert(sp == NULL);
    printf("OK\n");

    deleteVector(vi);
    deleteVector(vd);
    deleteVector(v1);
    deleteVector(v2);
    deleteVector(empty1);
    deleteVector(empty2);
}

// Запуск всех тестов
void run_all_tests(void)
{
    printf("     МОДУЛЬНЫЕ ТЕСТЫ\n");

    printf("\n--- Тесты операций над типами ---\n");
    test_int();
    test_double();
    test_complex();

    printf("\n--- Тесты DynamicArray ---\n");
    test_dynamic_array_int();

    printf("\n--- Тесты создания вектора ---\n");
    test_create_int();
    test_create_double();
    test_create_complex();

    printf("\n--- Тесты setElement/getElement ---\n");
    test_set_get_int();

    printf("\n--- Тесты vectorAdd ---\n");
    test_vectoradd_int();
    test_vectoradd_double();
    test_vectoradd_complex();

    printf("\n--- Тесты scalarProduct ---\n");
    test_scalar_int();
    test_scalar_double();
    test_scalar_complex();

    printf("\n--- Тесты ошибочных ситуаций ---\n");
    test_errors();

    printf("     ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n");
    printf("--------------------------------------\n");
}
