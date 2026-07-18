#ifndef STRINGS_H
#define STRINGS_H

#include <stdlib.h>
#include <string.h>

typedef struct strings {
    char *data;
    size_t length;
} strings;

int strings_is_valid(strings *str);
size_t strings_len(strings str);
strings strings_get(const char *c_str);
int strings_equal(strings a, strings b);
strings strings_part_from(strings str, size_t start_index);
strings strings_concat(strings str1, strings str2);
int strings_startswith(strings str, const char *c_str);
int strings_contains(strings str, const char *c_str);
void strings_destroy(strings *str);

#endif