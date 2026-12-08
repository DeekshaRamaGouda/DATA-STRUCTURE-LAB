#include <stdio.h>
#include <stdlib.h>

// Node structure for the Singly Linked List
struct Node {
    int data;
    struct Node* next;
};

// Helper function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// ================= STACK OPERATIONS (LIFO) =================

// Push: Insert at the beginning of the linked list
void push(struct Node** top, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = *top;
    *top = newNode;
    printf("Pushed %d onto the Stack.\n", data);
}

// Pop: Remove from the beginning of the linked list
void pop(struct Node** top) {
    if (*top == NULL) {
        printf("Stack Underflow! Cannot pop.\n");
        return;
    }
    struct Node* temp = *top;
    printf("Popped %d from the Stack.\n", temp->data);
    *top = (*top)->next;
    free(temp);
}

// ================= QUEUE OPERATIONS (FIFO) =================

// Enqueue: Insert at the end of the linked list
void enqueue(struct Node** front, struct Node** rear, int data) {
    struct Node* newNode = createNode(data);
    if (*rear == NULL) {
        *front = *rear = newNode;
    } else {
        (*rear)->next = newNode;
        *rear = newNode;
    }
    printf("Enqueued %d into the Queue.\n", data);
}

// Dequeue: Remove from the beginning of the linked list
void dequeue(struct Node** front, struct Node** rear) {
    if (*front == NULL) {
        printf("Queue Underflow! Cannot dequeue.\n");
        return;
    }
    struct Node* temp = *front;
    printf("Dequeued %d from the Queue.\n", temp->data);
    *front = (*front)->next;

    // If the queue becomes empty, reset rear to NULL
    if (*front == NULL) {
        *rear = NULL;
    }
    free(temp);
}

// ================= DISPLAY FUNCTION =================

void display(struct Node* head) {
    if (head == NULL) {
        printf("Empty\n");
        return;
    }
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// ================= MAIN FUNCTION =================

int main() {
    struct Node* stackTop = NULL;
    struct Node* queueFront = NULL;
    struct Node* queueRear = NULL;
    int choice, val;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Stack: Push\n");
        printf("2. Stack: Pop\n");
        printf("3. Stack: Display\n");
        printf("4. Queue: Enqueue\n");
        printf("5. Queue: Dequeue\n");
        printf("6. Queue: Display\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &val);
                push(&stackTop, val);
                break;
            case 2:
                pop(&stackTop);
                break;
            case 3:
                printf("Stack: ");
                display(stackTop);
                break;
            case 4:
                printf("Enter value to enqueue: ");
                scanf("%d", &val);
                enqueue(&queueFront, &queueRear, val);
                break;
            case 5:
                dequeue(&queueFront, &queueRear);
                break;
            case 6:
                printf("Queue: ");
                display(queueFront);
                break;
            case 7:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
