#include "search.h"
#include <stdlib.h>
#include <stdint.h>

/*
 * TODO 1: Bad Character дүрмийн right хүснэгтийг байгуулах
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    /* Бүх байтын анхны утга -1 */
    for (size_t c = 0; c < 256; ++c) {
        right[c] = -1;
    }

    /* Хэв дэх хамгийн сүүлийн байрлалыг хадгалах */
    for (size_t j = 0; j < m; ++j) {
        right[pattern[j]] = (ptrdiff_t)j;
    }
}


/*
 * TODO 2: Boyer-Moore Bad Character хайлт
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    /* Оролтын шалгалт */
    if (m == 0 || pattern == NULL || emit == NULL ||
        (n > 0 && text == NULL)) {
        return SEARCH_BAD_ARGUMENT;
    }

    /* Хоосон текст эсвэл хэв текстээс урт */
    if (n == 0 || m > n) {
        return SEARCH_OK;
    }

    /* ptrdiff_t-д багтах эсэхийг шалгах */
    if (m > (size_t)PTRDIFF_MAX) {
        return SEARCH_NO_MEMORY;
    }

    /* Rightmost хүснэгт */
    ptrdiff_t right[256];

    bm_build_rightmost(pattern, m, right);

    size_t i = 0;

    /* Текстээр хэвийг зүүнээс баруун тийш шилжүүлнэ */
    while (i <= n - m) {

        ptrdiff_t j = (ptrdiff_t)m - 1;

        /* Хэвийг баруунаас зүүн тийш харьцуулах */
        while (j >= 0 &&
               pattern[(size_t)j] == text[i + (size_t)j]) {
            --j;
        }

        /* Бүтэн таарсан */
        if (j < 0) {

            /* Олдсон байрлалыг мэдээлэх */
            if (emit(i, context) != 0) {
                return SEARCH_OUTPUT_ERROR;
            }

            /* Давхцсан олдцыг алдахгүй */
            ++i;
        }
        else {

            /* Таараагүй байтын хамгийн баруун байрлал */
            ptrdiff_t r = right[text[i + (size_t)j]];

            /* Bad Character шилжилт */
            ptrdiff_t shift = j - r;

            /* Шилжилт хамгийн багадаа 1 */
            if (shift < 1) {
                shift = 1;
            }

            /* size_t overflow-оос хамгаалах */
            if ((size_t)shift > n - m - i) {
                break;
            }

            i += (size_t)shift;
        }
    }

    return SEARCH_OK;
}
