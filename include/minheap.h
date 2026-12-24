#ifndef MINHEAP_H
#define MINHEAP_H

#include "medicine.h"

#define MAX_HEAP_SIZE 100

typedef struct {
    Medicine medicines[MAX_HEAP_SIZE];
    int size;
} MinHeap;

void initializeHeap(MinHeap *heap);
int insertHeap(MinHeap *heap, Medicine medicine);
Medicine getMin(MinHeap *heap);
Medicine deleteMin(MinHeap *heap);
void heapify(MinHeap *heap, int index);
void displayHeap(MinHeap *heap);

#endif