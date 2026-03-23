#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "fieldinfo.h"

typedef struct DynamicArray
{
    void *data;
    int size;
    int capacity;
    const FieldInfo *typeInfo;
} DynamicArray;

DynamicArray *createDynamicArray(const FieldInfo *typeInfo, int capacity);
void deleteDynamicArray(DynamicArray *arr);
void pushBack(DynamicArray *arr, const void *element);
void *getElementDynamic(const DynamicArray *arr, int index);
void setElementDynamic(DynamicArray *arr, int index, const void *element);
int getSize(const DynamicArray *arr);
void printDynamicArray(const DynamicArray *arr);

#endif
