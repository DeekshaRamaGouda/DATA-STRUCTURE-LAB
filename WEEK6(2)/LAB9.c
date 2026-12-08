#include <stdio.h>
#include <stdlib.h>

// Structure for a Doubly Linked List Node
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

// Helper function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// a. Create a doubly linked list (by inserting at the end)
void createList(struct Node** head, int n) {
    int data;
    struct Node* temp = NULL;

    for (int i = 0; i < n; i++) {
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &data);
        struct Node* newNode = createNode(data);

        if (*head == NULL) {
            *head = newNode;
            temp = *head;
        } else {
            temp->next = newNode;
            newNode->prev = temp;
            temp = newNode;
        }
    }
}

// b. Insert a new node to the left of a specified node value
void insertLeft(struct Node** head, int targetVal, int newData) {
    if (*head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = *head;

    // Search for the target node
    while (temp != NULL && temp->data != targetVal) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node with value %d not found.\n", targetVal);
        return;
    }

    struct Node* newNode = createNode(newData);

    // Case 1: Target node is the head node
    if (temp == *head) {
        newNode->next = *head;
        (*head)->prev = newNode;
        *head = newNode;
    }
    // Case 2: Target node is in the middle or at the end
    else {
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
    }
    printf("Inserted %d to the left of %d.\n", newData, targetVal);
}

// c. Delete a node based on a specific value
void deleteByValue(struct Node** head, int targetVal) {
    if (*head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;

    // Search for the node to delete
    while (temp != NULL && temp->data != targetVal) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node with value %d not found.\n", targetVal);
        return;
    }

    // Case 1: Deleting the head node
    if (temp == *head) {
        *head = temp->next;
        if (*head != NULL) {
            (*head)->prev = NULL;
        }
    }
    // Case 2: Deleting a middle or tail node
    else {
        temp->prev->next = temp->next;
        if (temp->next != NULL) {
            temp->next->prev = temp->prev;
        }
    }

    free(temp);
    printf("Deleted node with value %d.\n", targetVal);
}

// d. Display the contents of the list
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = head;
    printf("NULL <- ");
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) {
            printf(" <-> ");
        }
        temp = temp->next;
    }
    printf(" -> NULL\n");
}

int main() {
    struct Node* head = NULL;
    int choice, n, target, val;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST MENU ---\n");
        printf("1. Create Doubly Linked List\n");
        printf("2. Insert a node to the left of a node\n");
        printf("3. Delete a node by value\n");
        printf("4. Display the list\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (head != NULL) {
                    printf("List already exists.\n");
                } else {
                    printf("Enter number of nodes: ");
                    scanf("%d", &n);
                    createList(&head, n);
                }
                break;
            case 2:
                printf("Enter target node value: ");
                scanf("%d", &target);
                printf("Enter new value to insert: ");
                scanf("%d", &val);
                insertLeft(&head, target, val);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteByValue(&head, val);
                break;
            case 4:
                displayList(head);
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
