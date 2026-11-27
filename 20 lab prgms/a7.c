#include <stdio.h>
#include <limits.h>

#define MAX 100

typedef struct {
    int arr[MAX];
    int front, rear, size;
} Queue;

void init(Queue *q) { q->front = 0; q->rear = -1; q->size = 0; }
void enqueue(Queue *q, int x) {
    if (q->size == MAX) return;
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = x;
    q->size++;
}
int dequeue(Queue *q) {
    if (q->size == 0) return -1;
    int val = q->arr[q->front];
    q->front = (q->front + 1) % MAX;
    q->size--;
    return val;
}

void findMinMax(Queue *q) {
    if (q->size == 0) return;
    int minVal = INT_MAX, maxVal = INT_MIN;
    int n = q->size;

    for (int i = 0; i < n; i++) {
        int val = dequeue(q);
        if (val < minVal) minVal = val;
        if (val > maxVal) maxVal = val;
        enqueue(q, val); // Re-enqueue to preserve original queue
    }
    printf("Min: %d, Max: %d\n", minVal, maxVal);
}

int main() {
    Queue q;
    init(&q);
    enqueue(&q, 15); enqueue(&q, 42); enqueue(&q, 7); enqueue(&q, 23);

    findMinMax(&q);

    printf("Queue contents preserved: ");
    for (int i = 0; i < q.size; i++) {
        printf("%d ", q.arr[(q.front + i) % MAX]);
    }
    printf("\n");
    return 0;
}