#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sort.h"
#include "index.h"

#define BUFSIZE 8192

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Użycie: %s <plik.txt> <słowo1> [<słowo2> ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE *in = fopen(argv[1], "r");
    if (!in) {
        fprintf(stderr, "Nie można otworzyć pliku: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    int ile_slow = argc - 2;
    char **slowa = &argv[2];
    index_t index;
    initialize_index(ile_slow, slowa, &index);

    char buf[BUFSIZE];
    int line_no = 1;
    while (fgets(buf, BUFSIZE, in) != NULL) {
        for (int i = 0; i < ile_slow; i++) {
            if (word_in_line(slowa[i], buf)) {
                add_to_index(&index, i, line_no);
            }
        }
        line_no++;
    }
    fclose(in);

    qsort(index.lines, index.strings_number, sizeof(array_list_t), compare_by_lines_count);

    print_index(&index);
    for (int i = 0; i < ile_slow; i++) free(index.lines[i].number);
    free(index.lines);
    return EXIT_SUCCESS;
}