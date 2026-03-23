#ifndef TYPES_H
#define TYPES_H

#include "fieldinfo.h"

typedef struct
{
    double real;
    double imag;
} Complex;

const FieldInfo *getIntFieldInfo(void);
const FieldInfo *getDoubleFieldInfo(void);
const FieldInfo *getComplexFieldInfo(void);

#endif
