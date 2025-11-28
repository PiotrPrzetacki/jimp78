#ifndef INDEX_H
#define INDEX_H

#include "array_list.h"

typedef struct {
    char* string;
    array_list_t lines;
} index_entry_t;

typedef struct {
    int strings_number;
    index_entry_t* entries;
} index_t;

void initialize_index(index_t* index, int strings_number, char** strings);
void add_to_index(index_t* index, int i, int line);
void print_index(index_t* index);
int word_in_line(const char* word, const char* line);

#endif