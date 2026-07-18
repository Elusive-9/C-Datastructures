#include "../header/queue.h"

int queue_is_valid(queue *queue) {
    if (!queue) return 0;
    if (queue->elementSize == 0) return 0;
    if (queue->size > queue->capacity) return 0;
    if (queue->capacity > 0 && !queue->data) return 0;
    if (queue->front >= queue->capacity) return 0;
    if (queue->back >= queue->capacity) return 0;

    return 1;
}

static int queue_resize(queue *queue, size_t capacity) {
    if (capacity < queue->size) return 0;
    if (capacity > SIZE_MAX / queue->elementSize) return 0;

    void *data = malloc(capacity * queue->elementSize);
    if (data == NULL) return 0;

    for (size_t i = 0; i < queue->size; ++i) {
        size_t index = (queue->front + i) % queue->capacity;
        memcpy((char *)data + i * queue->elementSize, (char *)queue->data + index * queue->elementSize, queue->elementSize);
    }
    
    free(queue->data);
    queue->data = data;
    queue->capacity = capacity;
    queue->front = 0;
    queue->back = queue->size;

    return 1;
}

queue queue_create(size_t elementSize, size_t capacity) {
    queue queue = {0};
    if (elementSize == 0) return queue;
    if (capacity > SIZE_MAX / elementSize) return queue;

    capacity = (capacity >= 4) ? capacity : 4;
    queue.data = malloc(capacity * elementSize);

    if (queue.data == NULL) return queue;

    queue.capacity = capacity;
    queue.size = 0;
    queue.elementSize = elementSize;
    queue.front = 0;
    queue.back = 0;

    return queue;
}

void queue_enqueue(queue *queue, const void* element) {
    if (!queue_is_valid(queue)) return;
    if (!element) return;

    if (queue->size == queue->capacity) {
        size_t capacity = queue->capacity * 2;
        capacity = (capacity >= 4) ? capacity : 4;
        if (!queue_resize(queue, capacity)) return;
    }

    void* memory = (char*)queue->data + queue->back * queue->elementSize;
    memcpy(memory, element, queue->elementSize);

    queue->back = (queue->back + 1) % queue->capacity;

    ++queue->size;
}

void queue_dequeue(queue *queue, void *value) {
    if (!queue_is_valid(queue)) return;
    if (queue->size == 0) return;
    if (value == NULL) return;

    void* memory = (char *)queue->data + queue->front * queue->elementSize;
    memcpy(value, memory, queue->elementSize);

    queue->front = (queue->front + 1) % queue->capacity;
    --queue->size;

    if (queue->capacity > 4 && queue->size <= queue->capacity / 4) {
        size_t capacity = queue->capacity / 2;
        if (capacity < 4) capacity = 4;
        queue_resize(queue, capacity);
    }
}

void *queue_peek(queue *queue) {
    if (!queue_is_valid(queue)) return NULL;
    if (queue->size == 0) return NULL;

    return (char *)queue->data + queue->front * queue->elementSize;
}

void queue_clear(queue *queue, destructor_fn destructor) {
    if (!queue_is_valid(queue)) return;

    if (destructor) {
        for (size_t i = 0; i < queue->size; ++i) {
            size_t index = (queue->front + i) % queue->capacity;
            void *element = (char *)queue->data + index * queue->elementSize;
            destructor(element);
        }
    }

    queue->size = 0;
    queue->front = 0;
    queue->back = 0;
}

void queue_destroy(queue *queue, destructor_fn destructor) {
    if (!queue_is_valid(queue)) return;

    if (destructor) {
        for (size_t i = 0; i < queue->size; ++i) {
            size_t index = (queue->front + i) % queue->capacity;
            void *element = (char *)queue->data + index * queue->elementSize;
            destructor(element);
        }
    }

    free(queue->data);
    queue->data = NULL;
    queue->size = 0;
    queue->capacity = 0;
    queue->elementSize = 0;
    queue->front = 0;
    queue->back = 0;
}