#include "../header/bitset.h"

bitset bitset_create(size_t bitset_byte_size) {
    bitset bitset = {0};

    bitset.data = calloc(bitset_byte_size, 1);
    
    if (bitset.data == NULL) return bitset;
    bitset.size = bitset_byte_size * 8;

    return bitset;
}

int bitset_get(bitset *bitset, size_t bit) {
    if (bitset == NULL || bitset->data == NULL) return 0;
    if (bit >= bitset->size) return 0;

    unsigned char byte = ((unsigned char*)bitset->data)[bit / 8];
    unsigned char bit_mask = 1 << (bit % 8);
    return byte & bit_mask ? 1 : 0;
}

void bitset_set(bitset *bitset, size_t bit, int value) {
    if (bitset == NULL || bitset->data == NULL) return;
    if (bit >= bitset->size) return;

    unsigned char *data = (unsigned char*)bitset->data;
    unsigned char bit_mask = 1 << (bit % 8);
    data[bit / 8] = value ? data[bit / 8] | bit_mask : data[bit / 8] & ~bit_mask;
}

void bitset_invert(bitset *bitset) {
    if (bitset == NULL || bitset->data == NULL) return;
    
    unsigned char *data = (unsigned char*)bitset->data;

    for (int i = 0; i < (bitset->size / 8); ++i) {
        data[i] = ~data[i];
    }
}

void bitset_fill(bitset* bitset) {
    if (bitset == NULL || bitset->data == NULL) return;

    memset(bitset->data, 0xFF, bitset->size / 8);
}

void bitset_clear(bitset *bitset) {
    if (bitset == NULL || bitset->data == NULL) return;

    memset(bitset->data, 0, bitset->size / 8);
}

void bitset_destroy(bitset *bitset) {
    if (bitset == NULL || bitset->data == NULL) return;

    free(bitset->data);
    bitset->data = NULL;
    bitset->size = 0;
}