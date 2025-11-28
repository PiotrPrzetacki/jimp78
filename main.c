#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sort.h"
#include "index.h"

#define BUFSIZE 8192

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Uzycie: %s <plik.txt> <slowo1> [<slowo2> ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE *in = fopen(argv[1], "r");
    if (!in) {
        fprintf(stderr, "Nie można otworzyc pliku: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    int word_count = argc - 2;
    char **words = &argv[2];
    index_t index;
    initialize_index(&index, word_count, words);

    char buf[BUFSIZE];
    int line_no = 1;
    while (fgets(buf, BUFSIZE, in) != NULL) {
        for (int i = 0; i < word_count; i++) {
            if (word_in_line(words[i], buf)) {
                add_to_index(&index, i, line_no);
            }
        }
        line_no++;
    }
    fclose(in);

    qsort(index.entries, index.strings_number, sizeof(index_entry_t), compare_by_lines_count);

    print_index(&index);
    for (int i = 0; i < word_count; i++) free(index.entries[i].lines.number);
    free(index.entries);
    return EXIT_SUCCESS;
}