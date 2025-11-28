#include "sort.h"
#include "array_list.h"

int compare_by_lines_count(const void* a, const void* b) {
    const array_list_t *al1 = (const array_list_t *)a;
    const array_list_t *al2 = (const array_list_t *)b;
    return (al1->length - al2->length);
}