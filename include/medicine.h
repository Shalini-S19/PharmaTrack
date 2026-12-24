#ifndef MEDICINE_H
#define MEDICINE_H

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int medicineID;
    char medicineName[50];
    char category[30];
    int quantity;
    float price;
    Date expiryDate;
} Medicine;

#endif