#include <stdio.h>
#include <stdlib.h>

// Structure representing a node in the singly linked list
struct Node {
    int data;
    struct Node* next;
};

// Helper function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Helper function to free an existing list
void freeList(struct Node** head) {
    struct Node* temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// Create a linked list with 'n' nodes
struct Node* createList(int n) {
    if (n <= 0) {
        printf("Number of nodes must be greater than 0.\n");
        return NULL;
    }

    struct Node* head = NULL;
    struct Node* tail = NULL;
    int value;

    for (int i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        scanf("%d", &value);
        struct Node* newNode = createNode(value);

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    return head;
}

// Display the contents of a linked list
void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// 1. Sort the linked list in ascending order (Bubble Sort by swapping data)
void sortList(struct Node* head) {
    if (head == NULL || head->next == NULL) {
        printf("List sorted.\n");
        return;
    }

    int swapped;
    struct Node* ptr1;
    struct Node* lastPtr = NULL;

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lastPtr) {
            if (ptr1->data > ptr1->next->data) {
                int temp = ptr1->data;
                ptr1->data = ptr1->next->data;
                ptr1->next->data = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lastPtr = ptr1;
    } while (swapped);

    printf("Linked list sorted in ascending order.\n");
}

// 2. Reverse the linked list (Iterative 3-pointer approach)
struct Node* reverseList(struct Node* head) {
    struct Node* prev = NULL;
    struct Node* current = head;
    struct Node* next = NULL;

    while (current != NULL) {
        next = current->next;   // Store next node
        current->next = prev;   // Reverse current node's pointer
        prev = current;         // Move prev one step forward
        current = next;         // Move current one step forward
    }

    printf("Linked list reversed.\n");
    return prev;
}

// 3. Concatenate second list at the end of the first list
struct Node* concatenateLists(struct Node* head1, struct Node* head2) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }

    struct Node* temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;

    printf("Second list concatenated to the first list.\n");
    return head1;
}

int main() {
    struct Node* list1 = NULL;
    struct Node* list2 = NULL;
    int choice, n;

    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Create List 1\n");
        printf("2. Create List 2\n");
        printf("3. Display List 1\n");
        printf("4. Display List 2\n");
        printf("5. Sort List 1\n");
        printf("6. Reverse List 1\n");
        printf("7. Concatenate List 2 into List 1\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                freeList(&list1);
                printf("Enter number of nodes for List 1: ");
                scanf("%d", &n);
                list1 = createList(n);
                break;
            case 2:
                freeList(&list2);
                printf("Enter number of nodes for List 2: ");
                scanf("%d", &n);
                list2 = createList(n);
                break;
            case 3:
                printf("List 1: ");
                display(list1);
                break;
            case 4:
                printf("List 2: ");
                display(list2);
                break;
            case 5:
                sortList(list1);
                printf("Sorted List 1: ");
                display(list1);
                break;
            case 6:
                list1 = reverseList(list1);
                printf("Reversed List 1: ");
                display(list1);
                break;
            case 7:
                list1 = concatenateLists(list1, list2);
                list2 = NULL; // Avoid dangling/shared pointer issues
                printf("Concatenated List 1: ");
                display(list1);
                break;
            case 8:
                freeList(&list1);
                freeList(&list2);
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1-8.\n");
        }
    }
}
