#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the end of the list
void insertEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to display the linked list
void displayList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// 1. Sort the linked list (Bubble Sort by swapping data)
void sortList(struct Node* head) {
    if (head == NULL) return;
    int swapped;
    struct Node* ptr1;
    struct Node* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            if (ptr1->data > ptr1->next->data) {
                int temp = ptr1->data;
                ptr1->data = ptr1->next->data;
                ptr1->next->data = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}

// 2. Reverse the linked list
void reverseList(struct Node** head) {
    struct Node* prev = NULL;
    struct Node* current = *head;
    struct Node* next = NULL;

    while (current != NULL) {
        next = current->next;   // Store next node
        current->next = prev;   // Reverse current node's pointer
        prev = current;         // Move pointers one position ahead
        current = next;
    }
    *head = prev;
}

// 3. Concatenate two linked lists
struct Node* concatenateLists(struct Node* head1, struct Node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    struct Node* temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    return head1;
}

int main() {
    struct Node* list1 = NULL;
    struct Node* list2 = NULL;
    int n1, n2, val;

    // Input for List 1
    printf("Enter number of elements in List 1: ");
    scanf("%d", &n1);
    printf("Enter %d elements for List 1: ", n1);
    for (int i = 0; i < n1; i++) {
        scanf("%d", &val);
        insertEnd(&list1, val);
    }

    // Input for List 2
    printf("\nEnter number of elements in List 2: ");
    scanf("%d", &n2);
    printf("Enter %d elements for List 2: ", n2);
    for (int i = 0; i < n2; i++) {
        scanf("%d", &val);
        insertEnd(&list2, val);
    }

    printf("\nOriginal List 1: ");
    displayList(list1);

    // Operation 1: Sort List 1
    sortList(list1);
    printf("Sorted List 1:   ");
    displayList(list1);

    // Operation 2: Reverse List 1
    reverseList(&list1);
    printf("Reversed List 1: ");
    displayList(list1);

    // Operation 3: Concatenate List 1 and List 2
    printf("\nList 2:          ");
    displayList(list2);
    list1 = concatenateLists(list1, list2);
    printf("Concatenated List (List 1 + List 2): ");
    displayList(list1);

    return 0;
}
