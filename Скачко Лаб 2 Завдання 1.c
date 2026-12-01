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

bool queue_is_full(const CircularQueue *q) {
    return q->size == QUEUE_CAPACITY;
}

int queue_size(const CircularQueue *q) {
    return q->size;
}

/* Додавання елементу в кінець черг */
bool queue_enqueue(CircularQueue *q, int value) {
    if (queue_is_full(q)) {
        return false;
    }
    q->data[q->rear] = value;
    q->rear = (q->rear + 1) % QUEUE_CAPACITY;
    q->size++;
    return true;
}

/* Вилучення елементу з початку черги */
bool queue_dequeue(CircularQueue *q, int *out_value) {
    if (queue_is_empty(q)) {
        return false;
    }
    if (out_value != NULL) {
        *out_value = q->data[q->front];
    }
    q->front = (q->front + 1) % QUEUE_CAPACITY;
    q->size--;
    return true;
}

/* Перегляд першого елементу без вилучення */
bool queue_front(const CircularQueue *q, int *out_value) {
    if (queue_is_empty(q)) {
        return false;
    }
    if (out_value != NULL) {
        *out_value = q->data[q->front];
    }
    return true;
}

/* Очищення черги — O(1) */
void queue_clear(CircularQueue *q) {
    queue_init(q);
}

/*
 * Пошук та видалення першого мінімального елементу з черги
 */
bool queue_find_and_remove_min(CircularQueue *q, int *out_min) {
    if (queue_is_empty(q)) {
        return false;
    }

    int min_pos = 0;
    int min_val = q->data[q->front];

    for (int k = 1; k < q->size; k++) {
        int idx = (q->front + k) % QUEUE_CAPACITY;
        if (q->data[idx] < min_val) {
            min_val = q->data[idx];
            min_pos = k;
        }
    }

    /* Циклічний зсув елементів правору*/
    for (int k = min_pos; k < q->size - 1; k++) {
        int dst = (q->front + k) % QUEUE_CAPACITY;
        int src = (q->front + k + 1) % QUEUE_CAPACITY;
        q->data[dst] = q->data[src];
    }

    q->rear = (q->rear - 1 + QUEUE_CAPACITY) % QUEUE_CAPACITY;
    q->size--;

    if (out_min != NULL) {
        *out_min = min_val;
    }
    return true;
}

/* Виведення елементів черги від початку до кінця*/
void queue_print(const CircularQueue *q) {
    printf("Queue [size=%d, front=%d, rear=%d]: [", q->size, q->front, q->rear);
    for (int k = 0; k < q->size; k++) {
        int idx = (q->front + k) % QUEUE_CAPACITY;
        printf("%d", q->data[idx]);
        if (k + 1 < q->size) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main(void) {
    CircularQueue q;
    queue_init(&q);

    printf("=== Завдання 1: АТД Черга на циклічному масиві ===\n\n");

    /* 1. Базове заповнення черги */
    int initial[] = {42, 15, 8, 23, 4, 16, 4, 30};
    int n_init = (int)(sizeof(initial) / sizeof(initial[0]));
    for (int i = 0; i < n_init; i++) {
        queue_enqueue(&q, initial[i]);
    }
    printf("Початкова черга:\n");
    queue_print(&q);

    /* 2. Перевірка операцій */
    int val = 0;
    if (queue_front(&q, &val)) {
        printf("Перший елемент (front): %d\n", val);
    }
    for (int i = 0; i < 3; i++) {
        if (queue_dequeue(&q, &val)) {
            printf("Вилучено (dequeue): %d\n", val);
        }
    }
    queue_print(&q);

    /* 3. Демонстрація циклічного переходу */
    int extra[] = {50, 12, -5, 99, 7, 18, 25, 3, 11, 2, 14, 6};
    int n_extra = (int)(sizeof(extra) / sizeof(extra[0]));
    printf("\nДодаємо елементи для демонстрації циклічного переходу:\n");
    for (int i = 0; i < n_extra; i++) {
        if (!queue_enqueue(&q, extra[i])) {
            printf("  Черга заповнена, елемент %d не додано.\n", extra[i]);
        }
    }
    queue_print(&q);

    /* 4. Послідовний пошук та видалення мінімального елементу */
    printf("\nПошук та видалення мінімальних елементів:\n");
    for (int step = 1; step <= 4; step++) {
        int min_val = 0;
        if (queue_find_and_remove_min(&q, &min_val)) {
            printf("Крок %d: знайдено і видалено мінімум = %d\n", step, min_val);
            queue_print(&q);
        }
    }

    /* 5. очищення та спроба видалення з порожньої черги */
    queue_clear(&q);
    printf("\nПісля очищення:\n");
    queue_print(&q);
    if (!queue_find_and_remove_min(&q, &val)) {
        printf("Спроба видалення мінімуму з порожньої черги коректно повернула false.\n");
    }

    return 0;
}