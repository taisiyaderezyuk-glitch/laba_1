#ifndef FIELDINFO_H
#define FIELDINFO_H

#include <stddef.h>

typedef struct FieldInfo
{
    size_t size;
    void (*add)(const void *a, const void *b, void *result);
    void (*multiply)(const void *a, const void *b, void *result);
    void (*copy)(void *dest, const void *src);
    void (*print)(const void *elem);
    void (*scan)(void *elem);
    void (*free)(void *elem);
} FieldInfo;

#endif
