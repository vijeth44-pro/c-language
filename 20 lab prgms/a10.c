#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct {
    char names[MAX][50];
    int front, rear;
} TicketQueue;

void init(TicketQueue *q) { q->front = 0; q->rear = -1; }

void joinQueue(TicketQueue *q, char *name) {
    if (q->rear == MAX - 1) {
        printf("Queue is full!\n");
        return;
    }
    strcpy(q->names[++(q->rear)], name);
    printf("%s joined the ticket queue.\n", name);
}

void serveCustomer(TicketQueue *q) {
    if (q->front > q->rear) {
        printf("No customers waiting.\n");
        return;
    }
    printf("Ticket booked for: %s\n", q->names[(q->front)++]);
}

void displayQueue(TicketQueue *q) {
    if (q->front > q->rear) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Waiting customers: ");
    for (int i = q->front; i <= q->rear; i++) {
        printf("%s ", q->names[i]);
    }
    printf("\n");
}

int main() {
    TicketQueue q;
    init(&q);
    int choice;
    char name[50];

    while (1) {
        printf("\n1. Join Queue\n2. Serve Customer\n3. Display Queue\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter customer name: ");
                scanf("%s", name);
                joinQueue(&q, name);
                break;
            case 2:
                serveCustomer(&q);
                break;
            case 3:
                displayQueue(&q);
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}