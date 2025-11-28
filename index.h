#ifndef INDEX_H
#define INDEX_H
#include "array_list.h"

typedef struct {
    int strings_number;
    char **strings;
    array_list_t* lines;
} index_t;

void initialize_index(int strings_number, char **strings, index_t *index);
void add_to_index(index_t* index, int i, int line);
void print_index(index_t* index);
int word_in_line(const char* word, const char* line);

#endif