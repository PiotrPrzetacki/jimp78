#include "array_list.h"
#include <stdlib.h>

void initialize_array_list(array_list_t *array_list, int size) {
    array_list->number = malloc(size * sizeof(int));
    array_list->size = size;
    array_list->length = 0;
}

void add_to_array_list(array_list_t *array_list, int number) {
    if (array_list->length == array_list->size) {
        array_list->size *= 2;
        array_list->number = realloc(array_list->number, array_list->size * sizeof(int));
    }
    array_list->number[array_list->length++] = number;
}
     