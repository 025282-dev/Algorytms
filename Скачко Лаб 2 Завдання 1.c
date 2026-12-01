#include <stdbool.h>
#include <stdio.h>

#define QUEUE_CAPACITY 16

typedef struct {
    int data[QUEUE_CAPACITY];
    int front; /* індекс першого елементу */
    int rear;  /* індекс наступної вільної позиці*/
    int size;  /* поточна кількість елементів*/
} CircularQueue;

/* створення порожньої черги */
void queue_init(CircularQueue *q) {
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

/* Перевірка на порожність */
bool queue_is_empty(const CircularQueue *q) {
    return q->size == 0;
}