#ifndef VECTOR_H
#define VECTOR_H

#include "fieldinfo.h"
#include "dynamic_array.h"

typedef struct Vector
{
    DynamicArray *array;
    int length;
    const FieldInfo *typeInfo;
} Vector;

Vector *createVector(const FieldInfo *typeInfo, int length);
void deleteVector(Vector *v);
void *getElement(const Vector *v, int index);
void setElement(Vector *v, int index, const void *element);
Vector *vectorAdd(const Vector *a, const Vector *b);
void *scalarProduct(const Vector *a, const Vector *b);
void printVector(const Vector *v);
void inputVector(Vector *v);
int areVectorsCompatible(const Vector *a, const Vector *b);

#endif
