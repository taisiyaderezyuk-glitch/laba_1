#include "dynamic_array.h"
#include <stdio.h>
#include <stdlib.h>

// Создание динамического массива
DynamicArray *createDynamicArray(const FieldInfo *typeInfo, int capacity)
{
    if (capacity <= 0)
        capacity = 1;

    DynamicArray *arr = malloc(sizeof(DynamicArray));
    if (!arr)
        return NULL;

    arr->data = calloc((size_t)capacity, typeInfo->size);
    if (!arr->data)
    {
        free(arr);
        return NULL;
    }

    arr->size = 0;
    arr->capacity = capacity;
    arr->typeInfo = typeInfo;

    return arr;
}

// Удаление динамического массива
void deleteDynamicArray(DynamicArray *arr)
{
    if (!arr)
        return;

    free(arr->data);
    free(arr);
}

// Добавление элемента в конец
void pushBack(DynamicArray *arr, const void *element)
{
    if (!arr)
        return;

    if (arr->size >= arr->capacity)
    {
        arr->capacity *= 2;
        void *new_data = realloc(arr->data, arr->typeInfo->size * (size_t)arr->capacity);
        if (!new_data)
            return;
        arr->data = new_data;
    }

    void *dest = (char *)arr->data + (size_t)arr->size * arr->typeInfo->size;
    arr->typeInfo->copy(dest, element);
    arr->size++;
}

// Получение элемента по индексу
void *getElementDynamic(const DynamicArray *arr, int index)
{
    if (!arr || index < 0 || index >= arr->size)
        return NULL;
    return (char *)arr->data + (size_t)index * arr->typeInfo->size;
}

// Установка элемента по индексу
void setElementDynamic(DynamicArray *arr, int index, const void *element)
{
    if (!arr || index < 0 || index >= arr->size)
        return;

    void *dest = getElementDynamic(arr, index);
    if (arr->typeInfo->free)
    {
        arr->typeInfo->free(dest);
    }
    arr->typeInfo->copy(dest, element);
}

// Получение текущего размера
int getSize(const DynamicArray *arr)
{
    return arr ? arr->size : 0;
}

// Печать динамического массива
void printDynamicArray(const DynamicArray *arr)
{
    if (!arr)
    {
        printf("NULL\n");
        return;
    }

    printf("[");
    for (int i = 0; i < arr->size; i++)
    {
        const void *elem = getElementDynamic(arr, i);
        arr->typeInfo->print(elem);
        if (i < arr->size - 1)
        {
            printf(", ");
        }
    }
    printf("]");
}
