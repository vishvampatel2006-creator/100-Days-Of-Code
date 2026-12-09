#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 5

typedef struct {
    int arr[MAX];
    int front;
    int rear;
    int count;
} CircularQueue;

void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

bool isEmpty(const CircularQueue *q) {
    return q->count == 0;
}

bool isFull(const CircularQueue *q) {
    return q->count == MAX;
}

bool enqueue(CircularQueue *q, int value) {
    if (isFull(q)) {
        printf("Queue Overflow: cannot enqueue %d (queue is full).\n", value);
        return false;
    }
    q->rear = (q->rear + 1) % MAX;
    q->arr[q->rear] = value;
    q->count++;
    return true;
}

bool dequeue(CircularQueue *q, int *removedValue) {
    if (isEmpty(q)) {
        printf("Queue Underflow: cannot dequeue (queue is empty).\n");
        return false;
    }
    if (removedValue != NULL) {
        *removedValue = q->arr[q->front];
    }
    q->front = (q->front + 1) % MAX;
    q->count--;
    return true;
}

bool peek(const CircularQueue *q, int *frontValue) {
    if (isEmpty(q)) {
        printf("Queue is empty: nothing at front.\n");
        return false;
    }
    if (frontValue != NULL) {
        *frontValue = q->arr[q->front];
    }
    return true;
}

void display(const CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue: [empty] (count = 0/%d)\n", MAX);
        return;
    }
    printf("Queue (front -> rear): [");
    int idx = q->front;
    for (int i = 0; i < q->count; i++) {
        printf("%d", q->arr[idx]);
        if (i < q->count - 1) {
            printf(", ");
        }
        idx = (idx + 1) % MAX;
    }
    printf("] (count = %d/%d, front = %d, rear = %d)\n",
           q->count, MAX, q->front, q->rear);
}

static void runWrapAroundSmokeTest(CircularQueue *q) {
    int val = 0;
    printf("\n--- Running Automated Wrap-Around Test (MAX = %d) ---\n", MAX);
    initQueue(q);
    display(q);

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    display(q);

    if (dequeue(q, &val)) {
        printf("Dequeued: %d\n", val);
    }
    display(q);

    enqueue(q, 40);
    enqueue(q, 50);
    enqueue(q, 60); // Wraps rear around to index 0
    enqueue(q, 70); // Should trigger overflow
    display(q);

    if (peek(q, &val)) {
        printf("Front element (peek): %d\n", val);
    }
    printf("--- Test Complete ---\n\n");
}

int main(void) {
    CircularQueue q;
    initQueue(&q);

    runWrapAroundSmokeTest(&q);
    initQueue(&q);

    int choice = 0;
    int value = 0;

    while (1) {
        printf("Circular Queue Menu (MAX = %d):\n", MAX);
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek (Front)\n");
        printf("4. Display\n");
        printf("5. Check isEmpty / isFull\n");
        printf("6. Run Wrap-Around Test\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter integer value to enqueue: ");
                if (scanf("%d", &value) == 1) {
                    if (enqueue(&q, value)) {
                        printf("Enqueued %d.\n", value);
                    }
                } else {
                    printf("Invalid value.\n");
                    return EXIT_FAILURE;
                }
                break;
            case 2:
                if (dequeue(&q, &value)) {
                    printf("Dequeued %d.\n", value);
                }
                break;
            case 3:
                if (peek(&q, &value)) {
                    printf("Front element: %d\n", value);
                }
                break;
            case 4:
                display(&q);
                break;
            case 5:
                printf("isEmpty: %s | isFull: %s\n",
                       isEmpty(&q) ? "true" : "false",
                       isFull(&q) ? "true" : "false");
                break;
            case 6:
                runWrapAroundSmokeTest(&q);
                initQueue(&q);
                break;
            case 0:
                printf("Exiting.\n");
                return EXIT_SUCCESS;
            default:
                printf("Unknown choice. Try again.\n");
                break;
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}