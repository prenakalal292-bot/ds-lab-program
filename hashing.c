#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100 // Maximum hash table size (2-digit addresses: 00 to 99)

// Structure for an Employee Record
struct Employee {
    int key;          // 4-digit unique employee key
    char name[50];    // Employee name
    int flag;         // 0 = Empty, 1 = Occupied
};

struct Employee HT[MAX];
int m; // Size of the Hash Table

// Initialize all hash table slots as empty
void initHashTable() {
    for (int i = 0; i < m; i++) {
        HT[i].flag = 0;
        HT[i].key = -1;
        strcpy(HT[i].name, "EMPTY");
    }
}

// Hash Function: H(K) = K mod m
int hashFunction(int key) {
    return key % m;
}

// Insert an employee record into the Hash Table using Linear Probing
void insertRecord(int key, char name[]) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;

    // Linear probing to find an empty slot
    while (HT[index].flag == 1) {
        if (HT[index].key == key) {
            printf("Duplicate key %04d! Keys must be unique.\n", key);
            return;
        }
        i++;
        if (i == m) {
            printf("Hash Table Overflow! Cannot insert key %04d.\n", key);
            return;
        }
        index = (originalIndex + i) % m;
    }

    // Store the record at the resolved address
    HT[index].key = key;
    strcpy(HT[index].name, name);
    HT[index].flag = 1;

    if (i == 0) {
        printf("Record (Key: %04d) inserted at address %02d.\n", key, index);
    } else {
        printf("Collision occurred at %02d! Record (Key: %04d) resolved via Linear Probing to address %02d.\n",
               originalIndex, key, index);
    }
}

// Search for an employee record by 4-digit key
void searchRecord(int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;

    while (HT[index].flag != 0 && i < m) {
        if (HT[index].key == key) {
            printf("Record Found at address %02d -> Key: %04d, Name: %s\n",
                   index, HT[index].key, HT[index].name);
            return;
        }
        i++;
        index = (originalIndex + i) % m;
    }

    printf("Record with Key %04d not found in the Hash Table.\n", key);
}

// Display the entire Hash Table with 2-digit addresses
void displayHashTable() {
    printf("\n--- Hash Table Contents ---\n");
    printf("Address (L)\tKey (K)\t\tEmployee Name\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (HT[i].flag == 1) {
            printf("%02d\t\t%04d\t\t%s\n", i, HT[i].key, HT[i].name);
        } else {
            printf("%02d\t\t----\t\t[EMPTY]\n", i);
        }
    }
}

int main() {
    int n, key, choice;
    char name[50];

    printf("Enter the size of the Hash Table 'm' (1 to %d): ", MAX);
    scanf("%d", &m);

    if (m <= 0 || m > MAX) {
        printf("Invalid Hash Table size! Must be between 1 and %d.\n", MAX);
        return 1;
    }

    initHashTable();

    printf("Enter the number of employee records 'N' to insert initially: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        printf("\nEmployee %d:\n", i);
        printf("Enter 4-digit Key (1000-9999): ");
        scanf("%d", &key);
        printf("Enter Employee Name: ");
        scanf(" %[^\n]", name);
        insertRecord(key, name);
    }

    while (1) {
        printf("\n--- Hash Table Menu ---\n");
        printf("1. Insert Employee Record\n");
        printf("2. Search Employee Record\n");
        printf("3. Display Hash Table\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter 4-digit Key: ");
                scanf("%d", &key);
                printf("Enter Employee Name: ");
                scanf(" %[^\n]", name);
                insertRecord(key, name);
                break;
            case 2:
                printf("Enter 4-digit Key to search: ");
                scanf("%d", &key);
                searchRecord(key);
                break;
            case 3:
                displayHashTable();
                break;
            case 4:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-4.\n");
        }
    }
}
