#ifndef HASHING_H
#define HASHING_H

#include "medicine.h"
#include "inventory.h"

#define TABLE_SIZE 100

typedef struct {
    int medicineID;
    Node *medicineNode;
} HashEntry;

void initializeHashTable(HashEntry table[]);
int insertHash(HashEntry table[], Node *medicineNode);
Node *searchHash(HashEntry table[], int medicineID);
int deleteHash(HashEntry table[], int medicineID);

#endif