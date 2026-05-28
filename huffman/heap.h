#ifndef HEAP_H
#define HEAP_H

#include "tree.h"

typedef struct {
    HNode **data;
    int     size;
    int     capacity;
} MinHeap;

MinHeap *heap_create(int capacity);
void     heap_insert(MinHeap *h, HNode *node);
HNode   *heap_pop(MinHeap *h);
void     heap_free(MinHeap *h);

#endif
