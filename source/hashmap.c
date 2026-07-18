#include "../header/hashmap.h"

size_t hash_function(const void *key, size_t keySize) {
    const unsigned char *bytes = key;

    size_t hash = 14695981039346656037ULL;

    for (size_t i = 0; i < keySize; ++i) {
        hash ^= bytes[i];
        hash *= 1099511628211ULL;
    }

    return hash;
}

int hash_compare(const hashmap *hash, const void *hashKey, const void *foreignKey) {
    return memcmp(hashKey, foreignKey, hash->keySize) != 0;
}

void hashmap_insert_entry(hashmap *hash, entry *entr) {
    size_t index = hash_function(entr->key, hash->keySize) % hash->capacity;

    vector *bucket = &hash->entries[index];
    vector_push(bucket, entr);

    ++hash->size;
}

void hashmap_resize(hashmap *hash, size_t capacity) {
    vector *prev_entr = hash->entries;
    size_t old_capacity = hash->capacity;

    vector *new_entries = malloc(capacity * sizeof(vector));

    if (!new_entries) {
        return;
    }

    for (size_t i = 0; i < capacity; ++i) {
        new_entries[i] = vector_create(sizeof(entry));
    }

    hash->entries = new_entries;
    hash->capacity = capacity;
    hash->size = 0;

    for (size_t i = 0; i < old_capacity; ++i) {
        vector *bucket = &prev_entr[i];

        for (size_t j = 0; j < bucket->size; ++j) {
            entry entr = *(entry *)vector_at(bucket, j);

            hashmap_insert_entry(hash, &entr);
        }
        
        vector_destroy(bucket, NULL);
    }

    free(prev_entr);
}

int hashmap_is_valid(const hashmap *hash) {
    if (!hash) return 0;
    if (hash->entries == NULL) return 0;
    if (hash->capacity == 0) return 0;
    if (hash->keySize == 0 || hash->valueSize == 0) return 0;

    return 1;
}

hashmap hashmap_create(size_t keySize, size_t valueSize) {
    hashmap hash = {0};

    hash.capacity = (INITIAL_HASHMAP_CAPACITY >= 50) ? INITIAL_HASHMAP_CAPACITY : 50;
    hash.entries =  malloc(hash.capacity * sizeof(vector));

    if (!hash.entries) {
        hash.capacity = 0;
        return hash;
    }

    for (size_t i = 0; i < hash.capacity; ++i) {
        hash.entries[i] = vector_create(sizeof(entry));
    }

    hash.size = 0;
    hash.keySize = keySize;
    hash.valueSize = valueSize;

    return hash;
}

void hashmap_put(hashmap *hash, const void *key, const void *value) {
    if (!hashmap_is_valid(hash)) return;
    if (!key || !value) return;

    if ((double)hash->size / hash->capacity > 0.95) {
        hashmap_resize(hash, (size_t)(hash->capacity * 1.25));
    }

    size_t index = hash_function(key, hash->keySize) % hash->capacity;
    vector *bucket = &hash->entries[index];

    for (size_t i = 0; i < bucket->size; ++i) {
        entry *entryPtr = (entry *)vector_at(bucket, i);

        if (hash_compare(hash, key, entryPtr->key) == 0) {
            memcpy(entryPtr->value, value, hash->valueSize);
            return;
        }
    }

    entry entr = {0};

    entr.key = malloc(hash->keySize);
    entr.value = malloc(hash->valueSize);

    if (entr.key == NULL || entr.value  == NULL) {
        free(entr.key);
        free(entr.value);
        return;
    }

    memcpy(entr.key, key, hash->keySize);
    memcpy(entr.value, value, hash->valueSize);

    hashmap_insert_entry(hash, &entr);
}

void *hashmap_get_at(const hashmap *hash, const void *key) {
    if (!hashmap_is_valid(hash)) return NULL;
    if (!key) return NULL;

    size_t index = hash_function(key, hash->keySize) % hash->capacity;
    vector *bucket = &hash->entries[index];

    for (size_t i = 0; i < bucket->size; ++i) {
        entry *entryPtr = (entry *)vector_at(bucket, i);

        if (hash_compare(hash, key, entryPtr->key) == 0) {
            return entryPtr->value;
        }
    }
    
    return NULL;
}

void entry_destroy(const void *element) {
    if (!element) return;

    entry *entr = (entry *)element;
    free(entr->key);
    free(entr->value);
}

void hashmap_remove_at(hashmap *hash, const void *key) {
    if (!hashmap_is_valid(hash)) return;
    if (!key) return;

    size_t index = hash_function(key, hash->keySize) % hash->capacity;
    vector *bucket = &hash->entries[index];

    for (size_t i = 0; i < bucket->size; ++i) {
        entry *entryPtr = (entry *)vector_at(bucket, i);

        if (hash_compare(hash, key, entryPtr->key) == 0) {
            entry_destroy(entryPtr);
            vector_pop_at(bucket, i);
            vector_maintenance(bucket);
            --hash->size;
            return;
        }
    }
}

void hashmap_destroy(hashmap *hash) {
    if (!hash) return;

    if (hash->entries != NULL) {
        for (size_t i = 0; i < hash->capacity; ++i) {
            vector_destroy(&hash->entries[i], entry_destroy);
        }

        free(hash->entries);
    }

    hash->entries = NULL;
    hash->capacity = 0;
    hash->size = 0;
    hash->keySize = 0;
    hash->valueSize = 0;
}