
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

// 1. Medicine structure
struct Medicine {
    char medicineID[20];
    char batchID[20];
    char medicineName[50];
    int quantity;
    char expiryDate[20];
};

// 2. Linked list node
struct Node {
    struct Medicine data;
    struct Node *next;
};

// 3. Hash table
struct Node *hashTable[TABLE_SIZE] = {NULL};

// 4. Remove leading and trailing spaces
void trimSpaces(char str[]) {
    int start = 0;

    while (isspace((unsigned char)str[start])) {
        start++;
    }

    if (start > 0) {
        memmove(str, str + start, strlen(str + start) + 1);
    }

    int len = strlen(str);

    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

// 5. Safe string input
void readString(char str[], int size) {
    if (fgets(str, size, stdin) != NULL) {

        if (strchr(str, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        str[strcspn(str, "\n")] = '\0';

        trimSpaces(str);

    } else {
        str[0] = '\0';
    }
}

// 6. Hash function - DJB2
int hashFunction(char key[]) {
    unsigned long hash = 5381;

    for (int i = 0; key[i] != '\0'; i++) {
        hash = ((hash << 5) + hash)
               + (unsigned char)key[i];
    }

    return hash % TABLE_SIZE;
}

// 7. Search by Medicine ID
struct Node *searchMedicine(char medicineID[]) {
    int index = hashFunction(medicineID);

    struct Node *temp = hashTable[index];

    while (temp != NULL) {

        if (strcmp(temp->data.medicineID, medicineID) == 0) {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

// 8. Display medicine details
void displayMedicine(struct Medicine m) {
    printf("\n----------------------------------\n");
    printf("Medicine ID  : %s\n", m.medicineID);
    printf("Batch ID     : %s\n", m.batchID);
    printf("Medicine Name: %s\n", m.medicineName);
    printf("Quantity     : %d\n", m.quantity);
    printf("Expiry Date  : %s\n", m.expiryDate);
    printf("----------------------------------\n");
}

// 9. Insert medicine
void insertMedicine() {
    struct Medicine m;

    printf("\n========== ADD MEDICINE ==========\n");

    printf("Enter Medicine ID: ");
    readString(m.medicineID, sizeof(m.medicineID));

    if (m.medicineID[0] == '\0') {
        printf("Medicine ID cannot be empty!\n");
        return;
    }

    if (searchMedicine(m.medicineID) != NULL) {
        printf("Duplicate Medicine ID! Record not added.\n");
        return;
    }

    printf("Enter Batch ID: ");
    readString(m.batchID, sizeof(m.batchID));

    printf("Enter Medicine Name: ");
    readString(m.medicineName, sizeof(m.medicineName));

    if (m.batchID[0] == '\0' || m.medicineName[0] == '\0') {
        printf("Batch ID and Medicine Name cannot be empty!\n");
        return;
    }

    char quantityInput[30];

    printf("Enter Quantity: ");
    readString(quantityInput, sizeof(quantityInput));

    char *end;
    long quantity = strtol(quantityInput, &end, 10);

    if (quantityInput[0] == '\0' || *end != '\0' ||
        quantity < 0 || quantity > 2147483647L) {
        printf("Invalid quantity!\n");
        return;
    }

    m.quantity = (int)quantity;

    printf("Enter Expiry Date (DD-MM-YYYY): ");
    readString(m.expiryDate, sizeof(m.expiryDate));

    if (m.expiryDate[0] == '\0') {
        printf("Expiry date cannot be empty!\n");
        return;
    }

    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = m;

    int index = hashFunction(m.medicineID);

    // Separate Chaining
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("\nMedicine added successfully!\n");
    printf("Stored at Hash Index: %d\n", index);
}

// 10. Search by Medicine ID
void searchByMedicineID() {
    char id[20];

    printf("\nEnter Medicine ID: ");
    readString(id, sizeof(id));

    struct Node *result = searchMedicine(id);

    if (result != NULL) {
        printf("\nMedicine found!\n");
        displayMedicine(result->data);
    } else {
        printf("\nMedicine not found!\n");
    }
}

// 11. Search by Batch ID
void searchByBatchID() {
    char batch[20];
    int found = 0;

    printf("\nEnter Batch ID: ");
    readString(batch, sizeof(batch));

    for (int i = 0; i < TABLE_SIZE; i++) {

        struct Node *temp = hashTable[i];

        while (temp != NULL) {

            if (strcmp(temp->data.batchID, batch) == 0) {
                printf("\nMedicine found!\n");
                displayMedicine(temp->data);
                found = 1;
            }

            temp = temp->next;
        }
    }

    if (!found) {
        printf("\nNo medicine found for this Batch ID!\n");
    }
}

// 12. Display all medicines
void displayAllMedicines() {
    int found = 0;

    printf("\n========== ALL MEDICINES ==========\n");

    for (int i = 0; i < TABLE_SIZE; i++) {

        struct Node *temp = hashTable[i];

        while (temp != NULL) {

            printf("\nHash Index: %d\n", i);
            displayMedicine(temp->data);

            temp = temp->next;
            found = 1;
        }
    }

    if (!found) {
        printf("No medicine records available!\n");
    }
}

// 13. Delete medicine
void deleteMedicine() {
    char id[20];

    printf("\nEnter Medicine ID to delete: ");
    readString(id, sizeof(id));

    int index = hashFunction(id);

    struct Node *temp = hashTable[index];
    struct Node *previous = NULL;

    while (temp != NULL) {

        if (strcmp(temp->data.medicineID, id) == 0) {

            if (previous == NULL) {
                hashTable[index] = temp->next;
            } else {
                previous->next = temp->next;
            }

            free(temp);

            printf("\nMedicine deleted successfully!\n");
            return;
        }

        previous = temp;
        temp = temp->next;
    }

    printf("\nMedicine ID not found!\n");
}

// 14. Display hash table
void displayHashTable() {
    int found = 0;

    printf("\n========== HASH TABLE ==========\n");

    for (int i = 0; i < TABLE_SIZE; i++) {

        if (hashTable[i] != NULL) {

            printf("Bucket %d: ", i);

            struct Node *temp = hashTable[i];

            while (temp != NULL) {

                printf("[%s]", temp->data.medicineID);

                if (temp->next != NULL) {
                    printf(" -> ");
                }

                temp = temp->next;
            }

            printf(" -> NULL\n");
            found = 1;
        }
    }

    if (!found) {
        printf("Hash table is empty!\n");
    }
}

// 15. Free memory
void freeHashTable() {

    for (int i = 0; i < TABLE_SIZE; i++) {

        struct Node *temp = hashTable[i];

        while (temp != NULL) {

            struct Node *nextNode = temp->next;

            free(temp);

            temp = nextNode;
        }

        hashTable[i] = NULL;
    }
}

// 16. Main function
int main() {
    int choice = 0;
    char input[30];

    do {

        printf("\n\n====================================\n");
        printf("       PHARMATRACK MEDICINE SEARCH\n");
        printf("====================================\n");

        printf("1. Add Medicine\n");
        printf("2. Search by Medicine ID\n");
        printf("3. Search by Batch ID\n");
        printf("4. Display All Medicines\n");
        printf("5. Delete Medicine\n");
        printf("6. Display Hash Table\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");

        readString(input, sizeof(input));

        char *end;
        long option = strtol(input, &end, 10);

        if (input[0] == '\0' || *end != '\0' ||
            option < 1 || option > 7) {

            printf("\nInvalid choice! Enter 1 to 7.\n");
            continue;
        }

        choice = (int)option;

        switch (choice) {

            case 1:
                insertMedicine();
                break;

            case 2:
                searchByMedicineID();
                break;

            case 3:
                searchByBatchID();
                break;

            case 4:
                displayAllMedicines();
                break;

            case 5:
                deleteMedicine();
                break;

            case 6:
                displayHashTable();
                break;

            case 7:
                printf("\nThank you for using PharmaTrack!\n");
                freeHashTable();
                break;
        }

    } while (choice != 7);

    return 0;
}
