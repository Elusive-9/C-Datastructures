#ifndef HASHMAP_H
#define HASHMAP_H

#include "vector.h"

#define INITIAL_HASHMAP_CAPACITY    50

typedef struct entry {
    void *key;
    void *value;
} entry;

typedef struct hashmap {
    size_t capacity;
    size_t size;
    size_t keySize;
    size_t valueSize;
    vector *entries;
} hashmap;

int hashmap_is_valid(const hashmap *hash);
hashmap hashmap_create(size_t keySize, size_t valueSize);
void hashmap_put(hashmap *hash, const void *key, const void *value);
void *hashmap_get_at(const hashmap *hash, const void *key);
void hashmap_remove_at(hashmap *hash, const void *key);
void hashmap_destroy(hashmap *hash);

#endif