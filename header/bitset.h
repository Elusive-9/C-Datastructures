#ifndef BITSET_H
#define BITSET_H

#include <stdlib.h>
#include <string.h>

typedef unsigned char bit8;
typedef unsigned short bit16;
typedef unsigned int bit32;
typedef unsigned long long bit64;

typedef struct bitset {
    void *data;
    size_t size;
} bitset;

bitset bitset_create(size_t bitset_byte_size);
int bitset_get(bitset *bitset, size_t bit);
void bitset_set(bitset *bitset, size_t bit, int value);
void bitset_invert(bitset *bitset);
void bitset_fill(bitset* bitset);
void bitset_clear(bitset *bitset);
void bitset_destroy(bitset *bitset);

#endif