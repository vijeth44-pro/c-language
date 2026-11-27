#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

// Create a new node
struct Node* createNode(int value) {
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

// 1. Insert at beginning
void insertBeginning(int value) {
    struct Node *newNode = createNode(value);

    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }

    head = newNode;

    printf("Node inserted at beginning!\n");
}

// 2. Insert at end
void insertEnd(int value) {
    struct Node *newNode = createNode(value);

    if (head == NULL) {
        head = newNode;
        return;
    }

    struct Node *temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;

    printf("Node inserted at end!\n");
}

// 3. Insert at specified position
void insertMiddle(int value, int position) {
    if (position < 1) {
        printf("Invalid position!\n");
        return;
    }

    if (position == 1) {
        insertBeginning(value);
        return;
    }

    struct Node *temp = head;

    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position!\n");
        return;
    }

    struct Node *newNode = createNode(value);

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL) {
        temp->next->prev = newNode;
    }

    temp->next = newNode;

    printf("Node inserted successfully!\n");
}

// 4. Delete at beginning
void deleteBeginning() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    struct Node *temp = head;

    head = head->next;

    if (head != NULL) {
        head->prev = NULL;
    }

    free(temp);

    printf("First node deleted!\n");
}

// 5. Delete at specified position
void deletePosition(int position) {
    if (head == NULL || position < 1) {
        printf("Invalid position or empty list!\n");
        return;
    }

    struct Node *temp = head;

    for (int i = 1; i < position && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position!\n");
        return;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp);

    printf("Node deleted successfully!\n");
}

// 6. Delete at end
void deleteEnd() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    struct Node *temp = head;

    if (head->next == NULL) {
        free(head);
        head = NULL;
        printf("Last node deleted!\n");
        return;
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->prev->next = NULL;

    free(temp);

    printf("Last node deleted!\n");
}

// 7. Display the list
void display() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    struct Node *temp = head;

    printf("NULL <-> ");

    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// 8. Reverse the list
void reverse() {
    struct Node *current = head;
    struct Node *temp = NULL;

    while (current != NULL) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;

        current = current->prev;
    }

    if (temp != NULL) {
        head = temp->prev;
    }

    printf("List reversed successfully!\n");
}

// 9. Sort in ascending order
void sortList() {
    if (head == NULL || head->next == NULL) {
        printf("List is already sorted!\n");
        return;
    }

    struct Node *i, *j;
    int temp;

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    printf("List sorted successfully!\n");
}

// Helper: Append node to another list
void appendNode(struct Node **list, int value) {
    struct Node *newNode = createNode(value);

    if (*list == NULL) {
        *list = newNode;
        return;
    }

    struct Node *temp = *list;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;
}

// 10. Concatenate two lists
void concatenate(struct Node **list1, struct Node *list2) {
    if (list2 == NULL) {
        printf("Second list is empty!\n");
        return;
    }

    if (*list1 == NULL) {
        *list1 = list2;
        printf("Lists concatenated successfully!\n");
        return;
    }

    struct Node *temp = *list1;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = list2;
    list2->prev = temp;

    printf("Lists concatenated successfully!\n");
}

// Free all allocated memory
void freeList() {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main function
int main() {
    int choice, value, position;
    int n, i;

    struct Node *list2 = NULL;

    while (1) {
        printf("\n===== DOUBLY LINKED LIST =====\n");

        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Specified Position\n");
        printf("4. Delete at Beginning\n");
        printf("5. Delete at Specified Position\n");
        printf("6. Delete at End\n");
        printf("7. Display\n");
        printf("8. Reverse\n");
        printf("9. Sort\n");
        printf("10. Concatenate Two Lists\n");
        printf("11. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertBeginning(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertEnd(value);
                break;

            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                printf("Enter position: ");
                scanf("%d", &position);
                insertMiddle(value, position);
                break;

            case 4:
                deleteBeginning();
                break;

            case 5:
                printf("Enter position: ");
                scanf("%d", &position);
                deletePosition(position);
                break;

            case 6:
                deleteEnd();
                break;

            case 7:
                display();
                break;

            case 8:
                reverse();
                break;

            case 9:
                sortList();
                break;

            case 10:
                if (list2 != NULL) {
                    printf("Second list already exists!\n");
                    break;
                }

                printf("Enter number of nodes in second list: ");
                scanf("%d", &n);

                if (n < 0) {
                    printf("Invalid number of nodes!\n");
                    break;
                }

                for (i = 0; i < n; i++) {
                    printf("Enter value for node %d: ", i + 1);
                    scanf("%d", &value);
                    appendNode(&list2, value);
                }

                concatenate(&head, list2);
                list2 = NULL;
                break;

            case 11:
                freeList();
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
