#include "../header/strings.h"

size_t strings_cstr_len(const char *c_str) {
    size_t len = 0;
    while (c_str[len] != '\0') ++len;
    return len;
}

int strings_is_valid(strings *str) {
    if (!str) return 0;
    if (str->data == NULL) return 0;

    return 1;
}

size_t strings_len(strings str) {
    if (!strings_is_valid(&str)) return 0; 
    return str.length;
}

strings strings_get(const char *c_str) {
    strings str = {0};
    if (!c_str) return str;

    str.length = strings_cstr_len(c_str);
    str.data = malloc(str.length + 1);
    if (!str.data) {
        str.length = 0;
        return str;
    }

    memcpy(str.data, c_str, str.length + 1);
    return str;
}

int strings_equal(strings a, strings b) {
    if (!strings_is_valid(&a) && !strings_is_valid(&b)) return 0;
    if (!strings_is_valid(&a) || !strings_is_valid(&b)) return 1;
    if (a.length != b.length) return 1;

    for (size_t i = 0; i < a.length; ++i) {
        if (a.data[i] != b.data[i]) return 1;
    }

    return 0;
}

strings strings_part_from(strings str, size_t start_index) {
    if (!strings_is_valid(&str)) return (strings){0};
    if (start_index >= str.length) return (strings){0};

    strings result;

    result.length = str.length - start_index;
    result.data = malloc(result.length + 1);
    
    if (!result.data) return (strings){0};
    
    memcpy(result.data, str.data + start_index, result.length);
    result.data[result.length] = '\0';

    return result;
}

strings strings_concat(strings str1, strings str2) {
    strings result = {0};

    if (!str1.data) str1.length = 0;
    if (!str2.data) str2.length = 0;

    result.length = str1.length + str2.length;
    result.data = malloc(str1.length + str2.length + 1);

    if (!result.data) {
        return result;
    }

    if (str1.data && str1.length > 0) memcpy(result.data, str1.data, str1.length);
    if (str2.data && str2.length > 0) memcpy(result.data + str1.length, str2.data, str2.length);

    result.data[result.length] = '\0';

    return result;
}

int strings_startswith(strings str, const char *c_str) {
    if (!strings_is_valid(&str) || c_str == NULL) return 0;

    size_t c_strlen = strings_cstr_len(c_str);

    if (str.length < c_strlen) return 0;

    for (size_t i = 0; i < c_strlen; ++i) {
        if (str.data[i] != c_str[i]) return 0;
    }

    return 1;
}

int strings_contains(strings str, const char *c_str) {
    if (!strings_is_valid(&str) || c_str == NULL) return 0;

    size_t c_strlen = strings_cstr_len(c_str);

    if (str.length < c_strlen) return 0;

    for (size_t i = 0; i <= str.length - c_strlen; ++i) {
        size_t j = 0;

        while (j < c_strlen) {
            if (str.data[i + j] != c_str[j]) break;
            ++j;
        }
        
        if (j == c_strlen) return 1;
    }

    return 0;
}

void strings_destroy(strings *str) {
    if (!strings_is_valid(str)) return;
    
    free(str->data);
    str->data = NULL;
    str->length = 0;
}