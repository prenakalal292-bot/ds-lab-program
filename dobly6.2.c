#include <stdio.h>
#include <stdlib.h>

// Structure representing a node in a doubly linked list
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* head = NULL;

// Helper function to allocate memory and create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// a. Create a doubly linked list with 'n' initial nodes
void createList(int n) {
    if (n <= 0) {
        printf("Number of nodes must be greater than 0.\n");
        return;
    }

    // Free existing list if re-creating
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    int value;
    struct Node* tail = NULL;

    for (int i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        scanf("%d", &value);
        struct Node* newNode = createNode(value);

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    printf("Doubly linked list created successfully with %d nodes.\n", n);
}

// b. Insert a new node to the left of a target node (by target value)
void insertLeft(int targetValue, int newValue) {
    if (head == NULL) {
        printf("List is empty! Cannot find target node %d.\n", targetValue);
        return;
    }

    struct Node* temp = head;
    while (temp != NULL && temp->data != targetValue) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Target node %d not found in the list.\n", targetValue);
        return;
    }

    struct Node* newNode = createNode(newValue);
    newNode->next = temp;
    newNode->prev = temp->prev;

    // If inserting to the left of the head node
    if (temp->prev == NULL) {
        head = newNode;
    } else {
        temp->prev->next = newNode;
    }
    temp->prev = newNode;

    printf("Inserted %d to the left of %d.\n", newValue, targetValue);
}

// c. Delete the node based on a specific value
void deleteByValue(int key) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Value %d not found in the list.\n", key);
        return;
    }

    // If the node to be deleted is the head node
    if (temp == head) {
        head = temp->next;
    }

    // Update next node's prev pointer if not deleting the last node
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    // Update previous node's next pointer if not deleting the head node
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    printf("Deleted node with value: %d\n", key);
    free(temp);
}

// d. Display the contents of the doubly linked list
void display() {
    if (head == NULL) {
        printf("Doubly linked list is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, n, value, target;

    while (1) {
        printf("\n--- Doubly Linked List Menu ---\n");
        printf("1. Create Doubly Linked List\n");
        printf("2. Insert New Node to the Left of a Node\n");
        printf("3. Delete Node by Specific Value\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of nodes to create: ");
                scanf("%d", &n);
                createList(n);
                break;
            case 2:
                printf("Enter target node value: ");
                scanf("%d", &target);
                printf("Enter new value to insert: ");
                scanf("%d", &value);
                insertLeft(target, value);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteByValue(value);
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-5.\n");
        }
    }
}
