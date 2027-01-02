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
    // Test medicine update
m3.expiryDate = (Date){1, 1, 2027};

assert(updateHeapMedicine(&heap, m3));
assert(getMin(&heap).medicineID == 103);

// Test deletion by medicine ID
assert(removeHeapByID(&heap, 103));
assert(heap.size == 1);
assert(getMin(&heap).medicineID == 101);

// Test deletion of a non-existing medicine
assert(!removeHeapByID(&heap, 999));

printf("\nUpdate and deletion tests passed!\n");
// Test empty heap
MinHeap emptyHeap;
initializeHeap(&emptyHeap);

assert(emptyHeap.size == 0);
assert(getMin(&emptyHeap).medicineID == 0);
assert(deleteMin(&emptyHeap).medicineID == 0);

// Test heap capacity
MinHeap fullHeap;
initializeHeap(&fullHeap);

Medicine testMedicine = {200, "TestMed", "Tablet", 10, 1.0,
                         {1, 1, 2028}};

for (int i = 0; i < MAX_HEAP_SIZE; i++) {
    testMedicine.medicineID = 200 + i;
    assert(insertHeap(&fullHeap, testMedicine));
}

assert(!insertHeap(&fullHeap, testMedicine));
// Test updating a non-existing medicine
Medicine unknownMedicine = {
    999, "Unknown", "Tablet", 10, 1.0, {1, 1, 2028}
};

assert(!updateHeapMedicine(&heap, unknownMedicine));

// Test removing medicine from an empty heap
assert(!removeHeapByID(&emptyHeap, 999));

// Test deleting the only medicine
MinHeap singleHeap;
initializeHeap(&singleHeap);

Medicine singleMedicine = {
    301, "SingleMed", "Tablet", 10, 2.0, {15, 5, 2028}
};

assert(insertHeap(&singleHeap, singleMedicine));
assert(singleHeap.size == 1);

Medicine lastRemoved = deleteMin(&singleHeap);

assert(lastRemoved.medicineID == 301);
assert(singleHeap.size == 0);

printf("\nAdditional edge-case tests passed!\n");
printf("\nEdge-case tests passed!\n");
// Test medicines with identical expiry dates
MinHeap tieHeap;
initializeHeap(&tieHeap);

Medicine tie1 = {501, "MedicineA", "Tablet", 10, 2.0,
                 {15, 6, 2027}};

Medicine tie2 = {502, "MedicineB", "Tablet", 10, 2.0,
                 {15, 6, 2027}};

Medicine tie3 = {503, "MedicineC", "Tablet", 10, 2.0,
                 {15, 6, 2027}};

assert(insertHeap(&tieHeap, tie2));
assert(insertHeap(&tieHeap, tie1));
assert(insertHeap(&tieHeap, tie3));

assert(getMin(&tieHeap).medicineID == 501);

printf("\nEqual expiry date priority test passed!\n");
    printf("\nALL MIN HEAP TESTS PASSED!\n");

    return 0;
}