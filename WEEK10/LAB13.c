#include <stdio.h>
#include <stdlib.h>

#define MAX 100  // Maximum size for 2-digit memory addresses (00 to 99)

// Structure to represent an Employee Record
struct Employee {
    int key;        // 4-digit employee key
    char name[50];  // Employee name
    int flag;       // 0 = Empty, 1 = Occupied
};

struct Employee HT[MAX]; // Hash Table
int m;                   // Number of memory locations in HT

// Initialize Hash Table locations as empty
void initializeTable() {
    for (int i = 0; i < m; i++) {
        HT[i].flag = 0;
        HT[i].key = -1;
    }
}

// Hash Function: Remainder Method H(K) = K mod m
int hashFunction(int key) {
    return key % m;
}

// Insert an employee record using Linear Probing
void insertRecord(int key, char name[]) {
    int index = hashFunction(key);
    int startIndex = index;
    int i = 0;

    // Linear probing to resolve collision
    while (HT[index].flag == 1) {
        if (HT[index].key == key) {
            printf("Duplicate key %d! Keys must be unique.\n", key);
            return;
        }
        printf("Collision occurred at address %02d for key %d. Probing next slot...\n", index, key);
        i++;
        index = (startIndex + i) % m;

        // If we looped back to the start, the table is full
        if (index == startIndex) {
            printf("Hash Table Overflow! Cannot insert key %d.\n", key);
            return;
        }
    }

    // Insert record into the found empty slot
    HT[index].key = key;
    snprintf(HT[index].name, sizeof(HT[index].name), "%s", name);
    HT[index].flag = 1;
    printf("Record (Key: %d, Name: %s) inserted at address %02d.\n", key, name, index);
}

// Search for an employee record by 4-digit key
void searchRecord(int key) {
    int index = hashFunction(key);
    int startIndex = index;
    int i = 0;

    while (HT[index].flag != 0) {
        if (HT[index].key == key) {
            printf("Record Found at address %02d -> Key: %d, Name: %s\n", index, HT[index].key, HT[index].name);
            return;
        }
        i++;
        index = (startIndex + i) % m;

        if (index == startIndex) {
            break;
        }
    }
    printf("Record with key %d not found in the Hash Table.\n", key);
}

// Display the Hash Table
void displayTable() {
    printf("\n--- HASH TABLE CONTENTS ---\n");
    printf("Address\t| Key\t| Employee Name\n");
    printf("------------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (HT[i].flag == 1) {
            printf("%02d\t| %d\t| %s\n", i, HT[i].key, HT[i].name);
        } else {
            printf("%02d\t| ----\t| [EMPTY]\n", i);
        }
    }
    printf("------------------------------------\n");
}

int main() {
    int n, key, choice;
    char name[50];

    printf("Enter the size of the Hash Table m (max 100 for 2-digit addresses): ");
    scanf("%d", &m);

    if (m <= 0 || m > MAX) {
        printf("Invalid table size! Must be between 1 and 100.\n");
        return 1;
    }

    initializeTable();

    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);
        printf("4-digit Key: ");
        scanf("%d", &key);

        if (key < 1000 || key > 9999) {
            printf("Invalid key! Please enter a 4-digit integer (1000-9999).\n");
            i--;
            continue;
        }

        printf("Employee Name: ");
        scanf("%s", name);

        insertRecord(key, name);
    }

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Display Hash Table\n");
        printf("2. Search Employee by Key\n");
        printf("3. Insert Another Employee\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayTable();
                break;
            case 2:
                printf("Enter 4-digit key to search: ");
                scanf("%d", &key);
                searchRecord(key);
                break;
            case 3:
                printf("Enter 4-digit Key: ");
                scanf("%d", &key);
                if (key < 1000 || key > 9999) {
                    printf("Invalid key! Must be 4 digits.\n");
                    break;
                }
                printf("Enter Employee Name: ");
                scanf("%s", name);
                insertRecord(key, name);
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
