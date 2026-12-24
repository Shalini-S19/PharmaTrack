#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "inventory.h"
#include "minheap.h"

void displayDashboard(Node *head, MinHeap *heap);
void displayExpiredMedicines(Node *head);
void displayExpiringSoon(Node *head);
void generateInventoryReport(Node *head);

#endif