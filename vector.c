#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

// Создание вектора заданной длины
Vector *createVector(const FieldInfo *typeInfo, int length)
{
    if (length <= 0)
        return NULL;

    Vector *v = malloc(sizeof(Vector));
    if (!v)
        return NULL;
    v->array = createDynamicArray(typeInfo, length);
    if (!v->array)
    {
        free(v);
        return NULL;
    }

    void *zero = calloc(1, typeInfo->size);
    if (!zero)
    {
        deleteDynamicArray(v->array);
        free(v);
        return NULL;
    }

    for (int i = 0; i < length; i++)
    {
        pushBack(v->array, zero);
    }
    free(zero);

    v->length = length;
    v->typeInfo = typeInfo;

    return v;
}

// Удаление вектора
void deleteVector(Vector *v)
{
    if (!v)
        return;
    deleteDynamicArray(v->array);
    free(v);
}

// Получение элемента по индексу
void *getElement(const Vector *v, int index)
{
    if (!v || index < 0 || index >= v->length)
        return NULL;
    return getElementDynamic(v->array, index);
}

// Установка элемента по индексу
void setElement(Vector *v, int index, const void *element)
{
    if (!v || index < 0 || index >= v->length)
        return;
    setElementDynamic(v->array, index, element);
}

// Проверка совместимости (одинаковый тип и длина)
int areVectorsCompatible(const Vector *a, const Vector *b)
{
    if (!a || !b)
        return 0;
    return (a->typeInfo == b->typeInfo) && (a->length == b->length);
}

// Сложение векторов
Vector *vectorAdd(const Vector *a, const Vector *b)
{
    if (!areVectorsCompatible(a, b))
    {
        printf("Ошибка: векторы несовместимы (разные типы или длины)!\n");
        return NULL;
    }

    Vector *result = createVector(a->typeInfo, a->length);
    if (!result)
        return NULL;

    for (int i = 0; i < a->length; i++)
    {
        void *dest = getElement(result, i);
        const void *elem_a = getElement(a, i);
        const void *elem_b = getElement(b, i);
        a->typeInfo->add(elem_a, elem_b, dest);
    }

    return result;
}

// Скалярное произведение
void *scalarProduct(const Vector *a, const Vector *b)
{
    if (!areVectorsCompatible(a, b))
    {
        printf("Ошибка: векторы несовместимы (разные типы или длины)!\n");
        return NULL;
    }

    if (a->length == 0)
    {
        printf("Ошибка: пустые векторы!\n");
        return NULL;
    }

    void *result = malloc(a->typeInfo->size);
    if (!result)
        return NULL;

    void *zero = calloc(1, a->typeInfo->size);
    if (!zero)
    {
        free(result);
        return NULL;
    }
    a->typeInfo->copy(result, zero);
    free(zero);

    for (int i = 0; i < a->length; i++)
    {
        const void *elem_a = getElement(a, i);
        const void *elem_b = getElement(b, i);

        void *product = malloc(a->typeInfo->size);
        if (!product)
        {
            free(result);
            return NULL;
        }
        a->typeInfo->multiply(elem_a, elem_b, product);

        void *sum = malloc(a->typeInfo->size);
        if (!sum)
        {
            free(product);
            free(result);
            return NULL;
        }
        a->typeInfo->add(result, product, sum);
        a->typeInfo->copy(result, sum);

        free(product);
        free(sum);
    }

    return result;
}

// Печать вектора
void printVector(const Vector *v)
{
    if (!v)
    {
        printf("NULL\n");
        return;
    }

    printf("[");
    for (int i = 0; i < v->length; i++)
    {
        const void *elem = getElement(v, i);
        v->typeInfo->print(elem);
        if (i < v->length - 1)
        {
            printf(", ");
        }
    }
    printf("]\n");
}

// Ввод вектора с клавиатуры
void inputVector(Vector *v)
{
    if (!v)
        return;

    printf("Введите %d элементов:\n", v->length);
    for (int i = 0; i < v->length; i++)
    {
        printf("Элемент %d: ", i + 1);
        void *elem = getElement(v, i);
        v->typeInfo->scan(elem);
    }
}
