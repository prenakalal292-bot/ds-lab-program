#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int queue[MAX];
int front = -1;
int rear = -1;
int maxSize;

int isFull() {
    return ((rear + 1) % maxSize == front);
}

int isEmpty() {
    return (front == -1);
}

void insert(int item) {
    if (isFull()) {
        printf("Queue Overflow! Cannot insert %d.\n", item);
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % maxSize;
    queue[rear] = item;
    printf("Inserted: %d\n", item);
}

void deleteItem() {
    if (isEmpty()) {
        printf("Queue Empty! Nothing to delete.\n");
        return;
    }
    int deleted = queue[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % maxSize;
    }
    printf("Deleted: %d\n", deleted);
}

void display() {
    if (isEmpty()) {
        printf("Queue Empty! Nothing to display.\n");
        return;
    }
    printf("Circular Queue elements: ");
    int i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % maxSize;
    }
    printf("\n");
}

int main() {
    int choice, value;

    printf("Enter the maximum size of the Circular Queue (up to %d): ", MAX);
    scanf("%d", &maxSize);

    if (maxSize <= 0 || maxSize > MAX) {
        printf("Invalid queue size!\n");
        return 1;
    }

    while (1) {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter integer to insert: ");
                scanf("%d", &value);
                insert(value);
                break;
            case 2:
                deleteItem();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Enter 1-4.\n");
        }
    }
}
