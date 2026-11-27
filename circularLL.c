#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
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
    newNode->next = NULL;

    return newNode;
}

// 1. Insert at beginning
void insertBeginning(int value) {
    struct Node *newNode = createNode(value);

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    struct Node *temp = head;

    while (temp->next != head) {
        temp = temp->next;
    }

    newNode->next = head;
    temp->next = newNode;
    head = newNode;

    printf("Node inserted at beginning!\n");
}

// 2. Insert at end
void insertEnd(int value) {
    struct Node *newNode = createNode(value);

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    struct Node *temp = head;

    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;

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

    if (head == NULL) {
        printf("Invalid position!\n");
        return;
    }

    struct Node *temp = head;

    for (int i = 1; i < position - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            printf("Invalid position!\n");
            return;
        }
    }

    struct Node *newNode = createNode(value);

    newNode->next = temp->next;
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

    if (head->next == head) {
        head = NULL;
        free(temp);
        printf("First node deleted!\n");
        return;
    }

    struct Node *last = head;

    while (last->next != head) {
        last = last->next;
    }

    head = head->next;
    last->next = head;

    free(temp);

    printf("First node deleted!\n");
}

// 5. Delete at specified position
void deletePosition(int position) {
    if (head == NULL || position < 1) {
        printf("Invalid position or empty list!\n");
        return;
    }

    if (position == 1) {
        deleteBeginning();
        return;
    }

    struct Node *temp = head;

    for (int i = 1; i < position - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            printf("Invalid position!\n");
            return;
        }
    }

    if (temp->next == head) {
        printf("Invalid position!\n");
        return;
    }

    struct Node *del = temp->next;

    temp->next = del->next;

    free(del);

    printf("Node deleted successfully!\n");
}

// 6. Delete at end
void deleteEnd() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    if (head->next == head) {
        free(head);
        head = NULL;
        printf("Last node deleted!\n");
        return;
    }

    struct Node *temp = head;

    while (temp->next->next != head) {
        temp = temp->next;
    }

    free(temp->next);
    temp->next = head;

    printf("Last node deleted!\n");
}

// 7. Display the list
void display() {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    struct Node *temp = head;

    printf("Circular Linked List: ");

    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(HEAD)\n");
}

// 8. Reverse the list
void reverse() {
    if (head == NULL || head->next == head) {
        printf("List is already reversed or has one node!\n");
        return;
    }

    struct Node *prev = head;
    struct Node *current = head->next;
    struct Node *next;

    while (current != head) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head->next = prev;
    head = prev;

    printf("List reversed successfully!\n");
}

// 9. Sort in ascending order
void sortList() {
    if (head == NULL || head->next == head) {
        printf("List is already sorted!\n");
        return;
    }

    struct Node *i, *j;
    int temp;

    for (i = head; i->next != head; i = i->next) {
        for (j = i->next; j != head; j = j->next) {

            if (i->data > j->data) {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }

        }
    }

    printf("List sorted successfully!\n");
}

// Helper: Append node to another circular list
void appendNode(struct Node **list, int value) {
    struct Node *newNode = createNode(value);

    if (*list == NULL) {
        *list = newNode;
        newNode->next = newNode;
        return;
    }

    struct Node *temp = *list;

    while (temp->next != *list) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = *list;
}

// 10. Concatenate two circular lists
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

    struct Node *last1 = *list1;
    struct Node *last2 = list2;

    while (last1->next != *list1) {
        last1 = last1->next;
    }

    while (last2->next != list2) {
        last2 = last2->next;
    }

    last1->next = list2;
    last2->next = *list1;

    printf("Lists concatenated successfully!\n");
}

// Free all allocated memory
void freeList() {
    if (head == NULL) {
        return;
    }

    struct Node *temp;

    while (head != NULL) {
        if (head->next == head) {
            free(head);
            head = NULL;
        } else {
            struct Node *last = head;

            while (last->next != head) {
                last = last->next;
            }

            temp = head;
            head = head->next;
            last->next = head;

            free(temp);
        }
    }
}

// Main function
int main() {
    int choice, value, position;
    int n, i;

    struct Node *list2 = NULL;

    while (1) {
        printf("\n===== CIRCULAR SINGLY LINKED LIST =====\n");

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
