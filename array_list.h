#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

typedef struct {
    int *number;
    int size;
    int length;
} array_list_t;

void initialize_array_list(array_list_t *array_list, int size);
void add_to_array_list(array_list_t *array_list, int number);

#endif