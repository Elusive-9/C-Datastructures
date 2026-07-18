#include "../header/main.h"

int main(void)
{
    queue queue = queue_create(sizeof(int), 4);
    
    printf("Size of queue struct: %i\n", (int)sizeof(queue));

    for (int i = 0; i < 30; ++i) {
        queue_enqueue(&queue, &(int){i});
    }

    printf("peek, front is: %i\n", *(int *)queue_peek(&queue));

    int value = 0;
    while (queue.size > 0) {
        queue_dequeue(&queue, &value);
        printf("%i ", value);
    }

    bitset bitset = bitset_create(sizeof(bit8));

    printf("\n\nSize of bitset struct: %i\n", (int)sizeof(bitset));

    for (int i = 0; i < bitset.size; i+=2) {
        bitset_set(&bitset, i, 1);
    }
    for (int i = 0; i < bitset.size; ++i) {
        printf("[%i]%i\t", i, bitset_get(&bitset, i));
    }
    printf("\n");

    bitset_invert(&bitset);
    for (int i = 0; i < bitset.size; ++i) {
        printf("[%i]%i\t", i, bitset_get(&bitset, i));
    }
    printf("\n");

    bitset_fill(&bitset);
    for (int i = 0; i < bitset.size; ++i) {
        printf("[%i]%i\t", i, bitset_get(&bitset, i));
    }

    strings str1 = strings_get("hello world!");
    strings str2 = strings_get("I am ");
    strings str3 = strings_get("different.");

    printf("\n\nSize of strings struct: %i\n", (int)sizeof(strings));
    printf("Checking of '%s' is the same as '%s'? - %i\n", str1.data, str2.data, strings_equal(str1, str2));
    printf("Checking of '%s' is the same as '%s'? - %i\n", str1.data, str3.data, strings_equal(str1, str3));

    strings substr = strings_part_from(str1, 2);
    printf("'%s' with size %i\n", substr.data, (int)substr.length);

    strings concat = strings_concat(str2, str3);
    printf("'%s' with size %i\n\n", concat.data, (int)concat.length);

    printf("does str1 contain 'world' - %i\n", strings_contains(str1, "world"));
    printf("does str1 start with 'hello' - %i\n", strings_startswith(str1, "hello"));
    printf("does str1 start with 'ello' - %i\n\n", strings_startswith(str1, "ello"));

    hashmap hash = hashmap_create(sizeof(int), sizeof(int));
    printf("Size of the hashmap struct: %d\n", (int)sizeof(hash));
    
    for (int i = 0; i <= 10; ++i) {
        hashmap_put(&hash, &(int){i}, &(int){i});
        printf("%i ", *(int*)hashmap_get_at(&hash, &i));
    }

    hashmap_remove_at(&hash, &(int){5});
    printf("\n");

    for (int i = 0; i <= 10; ++i) {
        int *value = hashmap_get_at(&hash, &i);

        if (value)
            printf("%i ", *value);
        else
            printf("- ");
    }
    
    vector arrayList = vector_create(sizeof(double));
    printf("\n\nSize of the vector struct: %d\n", (int)sizeof(arrayList));

    for (int i = 0; i <= 4; ++i) {
        vector_push(&arrayList, &(double){ i });
    }

    vector_push_at(&arrayList, &(double){ 6699.0 }, 3);

    for (int i = 0; i <= arrayList.size - 1; ++i) {
        printf("at index %d, value %.2f\n", i, *(double*)vector_at(&arrayList, i));
    }

    queue_destroy(&queue, NULL);

    bitset_destroy(&bitset);

    strings_destroy(&str1);
    strings_destroy(&str2);
    strings_destroy(&str3);
    strings_destroy(&substr);
    strings_destroy(&concat);

    hashmap_destroy(&hash);

    vector_destroy(&arrayList, NULL);
    
    getchar();
    return 0;
}