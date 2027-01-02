#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "medicine.h"
#include "inventory.h"
#include "hashing.h"
#include "minheap.h"
#include "dashboard.h"

Node *inventoryHead = NULL;

MinHeap expiryHeap;
HashEntry medicineTable[TABLE_SIZE];
// Clear invalid input from the keyboard buffer
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}
// Validate medicine expiry date
int isValidDate(Date date) {

  if (date.year < 1 || date.month < 1 || date.month > 12)
        return 0;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check leap year
    if ((date.year % 400 == 0) ||
        (date.year % 4 == 0 && date.year % 100 != 0)) {
        daysInMonth[1] = 29;
    }

    if (date.day < 1 || date.day > daysInMonth[date.month - 1])
        return 0;

    return 1;
}
// Calculate days remaining until medicine expiry
int daysUntilExpiry(Date expiryDate) {

    time_t currentTime = time(NULL);
    struct tm *today = localtime(&currentTime);

    if (today == NULL)
        return -1;

    struct tm current = *today;

    current.tm_hour = 0;
    current.tm_min = 0;
    current.tm_sec = 0;

    struct tm expiry = {0};

    expiry.tm_mday = expiryDate.day;
    expiry.tm_mon = expiryDate.month - 1;
    expiry.tm_year = expiryDate.year - 1900;

    time_t currentDate = mktime(&current);
    time_t expiryTime = mktime(&expiry);

    if (currentDate == (time_t)-1 || expiryTime == (time_t)-1)
        return -1;

    double difference = difftime(expiryTime, currentDate);

    return (int)(difference / 86400.0);
}
void displayExpiryStatus(Medicine medicine) {

    int days = daysUntilExpiry(medicine.expiryDate);

    printf("\nMedicine: %s", medicine.medicineName);

    if (days < 0)
        printf("\nStatus: EXPIRED (%d days ago)\n", -days);
    else if (days == 0)
        printf("\nStatus: EXPIRES TODAY!\n");
    else if (days <= 30)
        printf("\nStatus: EXPIRING SOON (%d days remaining)\n", days);
    else
        printf("\nStatus: SAFE (%d days remaining)\n", days);
}
// Display alert for the nearest-expiring medicine
void displayNearestExpiryAlert() {

    if (expiryHeap.size == 0) {
        printf("\nNo medicines available for expiry alerts!\n");
        return;
    }

    Medicine medicine = getMin(&expiryHeap);

    int days = daysUntilExpiry(medicine.expiryDate);

    printf("\n========== EXPIRY ALERT ==========\n");
    printf("Medicine: %s\n", medicine.medicineName);
    printf("Medicine ID: %d\n", medicine.medicineID);

    if (days < 0)
        printf("ALERT: MEDICINE EXPIRED %d DAYS AGO!\n", -days);
    else if (days == 0)
        printf("ALERT: MEDICINE EXPIRES TODAY!\n");
    else if (days <= 30)
        printf("ALERT: MEDICINE EXPIRING IN %d DAYS!\n", days);
    else
        printf("Status: SAFE - %d DAYS REMAINING\n", days);

    printf("==================================\n");
}
void displayInventoryWithStatus() {

    if (inventoryHead == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    Node *current = inventoryHead;

    printf("\n--- INVENTORY WITH EXPIRY STATUS ---\n");

    while (current != NULL) {
        printf("\nMedicine ID: %d", current->data.medicineID);
        displayExpiryStatus(current->data);

        current = current->next;
    }
}
// Add a new medicine
void addNewMedicine() {

    Medicine medicine;

    printf("\n--- ADD NEW MEDICINE ---\n");

   // Clear invalid input from the keyboard buffer
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

    if (findMedicine(inventoryHead, medicine.medicineID) != NULL) {
        printf("\nMedicine ID already exists!\n");
        return;
    }

    printf("Medicine Name (no spaces): ");

if (scanf("%49s", medicine.medicineName) != 1) {
    printf("\nInvalid medicine name!\n");
    clearInputBuffer();
    return;
}

printf("Category: ");

if (scanf("%29s", medicine.category) != 1) {
    printf("\nInvalid category!\n");
    clearInputBuffer();
    return;
}
  printf("Quantity: ");

if (scanf("%d", &medicine.quantity) != 1) {
    printf("\nInvalid input! Quantity must be a number.\n");
    clearInputBuffer();
    return;
}

if (medicine.quantity <= 0) {
    printf("\nQuantity must be greater than zero!\n");
    return;
}

printf("Price: ");

if (scanf("%f", &medicine.price) != 1) {
    printf("\nInvalid input! Price must be a number.\n");
    clearInputBuffer();
    return;
}

if (medicine.price <= 0) {
    printf("\nPrice must be greater than zero!\n");
    return;
}

   printf("Expiry Date (DD MM YYYY): ");

if (scanf("%d %d %d",
          &medicine.expiryDate.day,
          &medicine.expiryDate.month,
          &medicine.expiryDate.year) != 3) {

    printf("\nInvalid input! Enter the date using numbers (DD MM YYYY).\n");
    clearInputBuffer();
    return;
}

if (!isValidDate(medicine.expiryDate)) {
    printf("\nInvalid expiry date! Please enter a valid date.\n");
    return;
}
          if (!isValidDate(medicine.expiryDate)) {
    printf("\nInvalid expiry date! Please enter a valid date.\n");
    return;
}

    insertMedicine(&inventoryHead, medicine);

    Node *newNode = findMedicine(inventoryHead, medicine.medicineID);

    if (newNode == NULL) {
        printf("\nCould not add medicine to inventory!\n");
        return;
    }

    if (!insertHash(medicineTable, newNode)) {
        deleteMedicine(&inventoryHead, medicine.medicineID);
        printf("\nHash table is full. Medicine not added!\n");
        return;
    }

    if (!insertHeap(&expiryHeap, medicine)) {
        deleteHash(medicineTable, medicine.medicineID);
        deleteMedicine(&inventoryHead, medicine.medicineID);
        printf("\nExpiry heap is full. Medicine not added!\n");
        return;
    }

    printf("\nMedicine added successfully!\n");
    displayExpiryStatus(medicine);
}

// Search medicine using hashing
void searchMedicine() {

    int id;

    printf("\nEnter Medicine ID: ");
    scanf("%d", &id);

    Node *result = searchHash(medicineTable, id);

    if (result != NULL) {
        printf("\nMedicine Found!\n");
        printf("ID: %d\n", result->data.medicineID);
        printf("Name: %s\n", result->data.medicineName);
        printf("Quantity: %d\n", result->data.quantity);
        printf("Expiry: %02d/%02d/%04d\n",
               result->data.expiryDate.day,
               result->data.expiryDate.month,
               result->data.expiryDate.year);
    }
    else {
        printf("\nMedicine not found!\n");
    }
}

// Delete medicine from all data structures
void deleteMedicineRecord() {

    int id;

    printf("\nEnter Medicine ID to delete: ");
    scanf("%d", &id);

    Node *result = searchHash(medicineTable, id);

    if (result == NULL) {
        printf("\nMedicine not found!\n");
        return;
    }

    deleteHash(medicineTable, id);
    removeHeapByID(&expiryHeap, id);
    deleteMedicine(&inventoryHead, id);

    printf("\nMedicine deleted successfully!\n");
}

// Main menu
int main() {

    int choice;

    initializeHeap(&expiryHeap);
    initializeHashTable(medicineTable);

    do {

        printf("\n================================");
        printf("\n       PHARMATRACK SYSTEM");
        printf("\n================================");
        printf("\n1. Add Medicine");
        printf("\n2. Display Inventory");
        printf("\n3. Search Medicine");
        printf("\n4. Delete Medicine");
        printf("\n5. View Expiry Priority Queue");
        printf("\n10. Nearest Expiry Alert");
        printf("\n6. Dashboard");
        printf("\n7. Expired Medicines");
        printf("\n8. Expiring Soon");
        printf("\n9. Generate Inventory Report");
        printf("\n0. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
}
        switch (choice) {

            case 1:
                addNewMedicine();
                break;

            case 2:
                 displayInventoryWithStatus();
                 break;
            case 3:
                searchMedicine();
                break;

            case 4:
                deleteMedicineRecord();
                break;

            case 5:
                displayHeap(&expiryHeap);
                break;

            case 6:
                displayDashboard(inventoryHead, &expiryHeap);
                break;

            case 7:
                displayExpiredMedicines(inventoryHead);
                break;

            case 8:
                displayExpiringSoon(inventoryHead);
                break;

            case 9:
                generateInventoryReport(inventoryHead);
                break;

            case 0:
                printf("\nThank you for using PharmaTrack!\n");
                break;
            case 10:
                displayNearestExpiryAlert();
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}