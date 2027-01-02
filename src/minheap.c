#include <stdio.h>
#include "minheap.h"

// Compare medicines by expiry date
static int compareMedicines(Medicine a, Medicine b) {

    if (a.expiryDate.year != b.expiryDate.year)
        return a.expiryDate.year - b.expiryDate.year;

    if (a.expiryDate.month != b.expiryDate.month)
        return a.expiryDate.month - b.expiryDate.month;

    if (a.expiryDate.day != b.expiryDate.day)
        return a.expiryDate.day - b.expiryDate.day;

    return a.medicineID - b.medicineID;
}
// Initialize Min Heap
void initializeHeap(MinHeap *heap) {
    heap->size = 0;
}

// Swap two medicines
static void swap(Medicine *a, Medicine *b) {
    Medicine temp = *a;
    *a = *b;
    *b = temp;
}

// Insert medicine into Min Heap
int insertHeap(MinHeap *heap, Medicine medicine) {

    if (heap->size >= MAX_HEAP_SIZE)
        return 0;

    int i = heap->size;
    heap->medicines[i] = medicine;
    heap->size++;

    while (i > 0) {

        int parent = (i - 1) / 2;

        if (compareMedicines(heap->medicines[i],
                     heap->medicines[parent]) < 0) {

            swap(&heap->medicines[i],
                 &heap->medicines[parent]);

            i = parent;
        }
        else {
            break;
        }
    }

    return 1;
}

// Get medicine with earliest expiry
Medicine getMin(MinHeap *heap) {

    Medicine empty = {0};

    if (heap->size == 0)
        return empty;

    return heap->medicines[0];
}

// Restore Min Heap property
void heapify(MinHeap *heap, int index) {

    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

   if (left < heap->size &&
    compareMedicines(heap->medicines[left],
                     heap->medicines[smallest]) < 0) {

        smallest = left;
    }

   if (right < heap->size &&
    compareMedicines(heap->medicines[right],
                     heap->medicines[smallest]) < 0) {

        smallest = right;
    }

    if (smallest != index) {

        swap(&heap->medicines[index],
             &heap->medicines[smallest]);

        heapify(heap, smallest);
    }
}

// Remove medicine with earliest expiry
Medicine deleteMin(MinHeap *heap) {

    Medicine empty = {0};

    if (heap->size == 0)
        return empty;

    Medicine minMedicine = heap->medicines[0];

    heap->medicines[0] = heap->medicines[heap->size - 1];

    heap->size--;

    if (heap->size > 0)
        heapify(heap, 0);

    return minMedicine;
}
// Remove a medicine using its ID
int removeHeapByID(MinHeap *heap, int medicineID) {

    int index = -1;

    for (int i = 0; i < heap->size; i++) {
        if (heap->medicines[i].medicineID == medicineID) {
            index = i;
            break;
        }
    }

    if (index == -1)
        return 0;

    heap->medicines[index] = heap->medicines[heap->size - 1];
    heap->size--;

    // Rebuild heap
    for (int i = (heap->size / 2) - 1; i >= 0; i--) {
        heapify(heap, i);
    }

    return 1;
}
// Update medicine details in Min Heap
int updateHeapMedicine(MinHeap *heap, Medicine medicine) {

    int found = 0;

    for (int i = 0; i < heap->size; i++) {

        if (heap->medicines[i].medicineID == medicine.medicineID) {
            heap->medicines[i] = medicine;
            found = 1;
            break;
        }
    }

    if (!found)
        return 0;

    // Rebuild heap after updating
    for (int i = (heap->size / 2) - 1; i >= 0; i--) {
        heapify(heap, i);
    }

    return 1;
}
// Display Min Heap
void displayHeap(MinHeap *heap) {

    if (heap->size == 0) {
        printf("\nExpiry Priority Queue is empty!\n");
        return;
    }

    printf("\n--- EXPIRY PRIORITY QUEUE ---\n");

    for (int i = 0; i < heap->size; i++) {

        printf("\nMedicine ID: %d", heap->medicines[i].medicineID);
        printf("\nMedicine Name: %s", heap->medicines[i].medicineName);

        printf("\nExpiry Date: %02d/%02d/%04d\n",
               heap->medicines[i].expiryDate.day,
               heap->medicines[i].expiryDate.month,
               heap->medicines[i].expiryDate.year);
    }
}