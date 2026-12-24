#include <stdio.h>
#include <assert.h>
#include "minheap.h"

int main() {

    MinHeap heap;
    initializeHeap(&heap);

    Medicine m1 = {101, "Paracetamol", "Tablet", 50, 2.5,
                   {15, 6, 2027}};

    Medicine m2 = {102, "Amoxicillin", "Capsule", 30, 5.0,
                   {10, 3, 2027}};

    Medicine m3 = {103, "Cetirizine", "Tablet", 40, 3.0,
                   {20, 9, 2027}};

    assert(insertHeap(&heap, m1));
    assert(insertHeap(&heap, m2));
    assert(insertHeap(&heap, m3));

    printf("All medicines inserted successfully!\n");

    Medicine earliest = getMin(&heap);

    printf("\nEarliest Expiring Medicine: %s\n",
           earliest.medicineName);

    assert(earliest.medicineID == 102);

    displayHeap(&heap);

    Medicine removed = deleteMin(&heap);

    printf("\nRemoved Medicine: %s\n",
           removed.medicineName);

    assert(heap.size == 2);
    assert(getMin(&heap).medicineID == 101);

    printf("\nALL MIN HEAP TESTS PASSED!\n");

    return 0;
}