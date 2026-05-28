#include "heap.h"
#include <stdlib.h>

MinHeap *heap_create(int capacity) {
    MinHeap *h  = malloc(sizeof *h);
    h->data     = malloc(capacity * sizeof(HNode *));
    h->size     = 0;
    h->capacity = capacity;
    return h;
}

static void swap(HNode **a, HNode **b) {
    HNode *tmp = *a; *a = *b; *b = tmp;
}

static void sift_up(MinHeap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->data[parent]->freq <= h->data[i]->freq) break;
        swap(&h->data[parent], &h->data[i]);
        i = parent;
    }
}

static void sift_down(MinHeap *h, int i) {
    for (;;) {
        int smallest = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < h->size && h->data[l]->freq < h->data[smallest]->freq) smallest = l;
        if (r < h->size && h->data[r]->freq < h->data[smallest]->freq) smallest = r;
        if (smallest == i) break;
        swap(&h->data[i], &h->data[smallest]);
        i = smallest;
    }
}

void heap_insert(MinHeap *h, HNode *node) {
    h->data[h->size++] = node;
    sift_up(h, h->size - 1);
}

HNode *heap_pop(MinHeap *h) {
    HNode *top = h->data[0];
    h->data[0] = h->data[--h->size];
    sift_down(h, 0);
    return top;
}

void heap_free(MinHeap *h) {
    free(h->data);
    free(h);
}
