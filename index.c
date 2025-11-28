#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "index.h"

void initialize_index(index_t* index, int strings_number, char** strings) {
    index->strings_number = strings_number;
    index->entries = malloc(strings_number * sizeof(index_entry_t));
    for (int i = 0; i < strings_number; i++) {
        index->entries[i].string = strings[i];
        initialize_array_list(&index->entries[i].lines, 16);
    }
}

void add_to_index(index_t* index, int i, int line) {
    add_to_array_list(&index->entries[i].lines, line);
}

void print_index(index_t* index) {
    for (int i = 0; i < index->strings_number; i++) {
        printf("Slowo %s wystepuje w %d liniach: ", 
               index->entries[i].string, index->entries[i].lines.length);
        for (int j = 0; j < index->entries[i].lines.length; j++) {
            printf("%d", index->entries[i].lines.number[j]);
            if (j < index->entries[i].lines.length - 1) printf(", ");
        }
        if (index->entries[i].lines.length == 0) printf("Brak wystapien");
        printf("\n");
    }
}

// Funkcja szuka pełnych słów w linii oddzielonych spacjami/znakami interpunkcji
int word_in_line(const char* word, const char* line) {
    if (!word || !*word) return 0;
    size_t wlen = strlen(word);
    const char *p = line;
    while ((p = strstr(p, word)) != NULL) {
        int before_ok = (p == line) || !(isalnum((unsigned char)p[-1]) || p[-1] == '_');
        int after_ok  = (p[wlen] == '\0') || !(isalnum((unsigned char)p[wlen]) || p[wlen] == '_');
        if (before_ok && after_ok) return 1;
        p++;
    }
    return 0;
}