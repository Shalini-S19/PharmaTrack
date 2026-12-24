#ifndef INVENTORY_H
#define INVENTORY_H

#include "medicine.h"

typedef struct Node {
    Medicine data;
    struct Node *next;
} Node;

// Inventory operations
void insertMedicine(Node **head, Medicine medicine);
int deleteMedicine(Node **head, int medicineID);
Node *findMedicine(Node *head, int medicineID);
void displayMedicines(Node *head);

#endif