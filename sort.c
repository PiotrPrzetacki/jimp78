#include "sort.h"

int compare_by_lines_count(const void* a, const void* b) {
    const index_entry_t* entry1 = (const index_entry_t*)a;
    const index_entry_t* entry2 = (const index_entry_t*)b;
    // Sortowanie rosnąco według liczby linii
    return entry1->lines.length - entry2->lines.length;
}