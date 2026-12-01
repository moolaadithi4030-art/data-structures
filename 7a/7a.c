#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};
struct Node* head = NULL;
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void createList(int n) {
    int data;
    struct Node *newNode, *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
for (int i = 1; i <= n; i++) {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        newNode = createNode(data);

        if (head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            newNode->prev = temp;
            temp = newNode;
        }
    }
    printf("Doubly linked list created successfully.\n");

}


void insertLeft(int targetValue, int newValue) {
    if (head == NULL) {
        printf("List is empty. Cannot insert.\n");
        return;
    }

    struct Node* temp = head;

    while (temp != NULL && temp->data != targetValue) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Target node with value %d not found.\n", targetValue);
        return;
    }

    struct Node* newNode = createNode(newValue);

    if (temp == head) {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    else {
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    printf("Inserted %d to the left of %d.\n", newValue, targetValue);
}

void deleteByValue(int value) {
    if (head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;

    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node with value %d not found.\n", value);
        return;
    }
    if (temp == head) {
        head = temp->next;
        if (head != NULL) {
            head->prev = NULL;
        }
    }
    else {
        temp->prev->next = temp->next;
        if (temp->next != NULL) {
            temp->next->prev = temp->prev;
        }
    }

    free(temp);
    printf("Deleted node with value %d.\n", value);
}
void displayList() {
    if (head == NULL) {
        printf("List is empty.\n");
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
    int choice, n, target, val;

    while (1) {
        printf("\n--- Doubly Linked List Operations ---\n");
        printf("1. Create a doubly linked list\n");
        printf("2. Insert a node to the left of a node\n");
        printf("3. Delete a node by value\n");
        printf("4. Display the list\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of nodes: ");
                scanf("%d", &n);
                if (n > 0) {
                    createList(n);
                } else {
                    printf("Number of nodes must be greater than 0.\n");
                }
                break;

            case 2:
                printf("Enter the value of the existing node: ");
                scanf("%d", &target);
                printf("Enter the new value to insert: ");
                scanf("%d", &val);
                insertLeft(target, val);
                break;

            case 3:
                printf("Enter the value to delete: ");
                scanf("%d", &val);
                deleteByValue(val);
                break;

            case 4:
                displayList();
                break;

            case 5:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
