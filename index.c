#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "index.h"

void initialize_index(int strings_number, char **strings, index_t *index) {
    index->strings_number = strings_number;
    index->strings = strings;
    index->lines = malloc(strings_number * sizeof(array_list_t));
    for (int i = 0; i < strings_number; i++)
        initialize_array_list(&(index->lines[i]), 16);
}

void add_to_index(index_t* index, int i, int line) {
    add_to_array_list(&(index->lines[i]), line);
}

void print_index(index_t* index) {
    for (int i = 0; i < index->strings_number; i++) {
        printf("Slowo '%s' wystepuje w %d liniach: ", index->strings[i], index->lines[i].length);
        for (int j = 0; j < index->lines[i].length; j++)
            printf("%d%c", index->lines[i].number[j], (j < index->lines[i].length-1 ? ',' : '\n'));
        if (index->lines[i].length == 0) printf("Brak wystapien\n");
    }
}

// Funkcja: szuka pełnych słów w linii (oddzielonych spacjami/znakami interpunkcji)
int word_in_line(const char* word, const char* line) {
    char temp[8192];
    strncpy(temp, line, sizeof(temp)); temp[sizeof(temp)-1] = 0;
    char *token = strtok(temp, " \t\r\n,.!?;:\"()[]{}<>");
    while (token != NULL) {
        if (strcmp(token, word) == 0) return 1;
        token = strtok(NULL, " \t\r\n,.!?;:\"()[]{}<>");
    }
    return 0;
}