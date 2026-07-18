#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <string.h>

typedef void (*destructor_fn)(const void *);

typedef struct queue {
    void *data;
    size_t size;
    size_t capacity;
    size_t elementSize;
    size_t front;
    size_t back;
} queue;

int queue_is_valid(queue *queue);
queue queue_create(size_t elementSize, size_t capacity);
void queue_enqueue(queue *queue, const void* element);
void queue_dequeue(queue *queue, void *value);
void *queue_peek(queue *queue);
void queue_clear(queue *queue, destructor_fn destructor);
void queue_destroy(queue *queue, destructor_fn destructor);

#endif