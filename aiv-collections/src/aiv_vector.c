#include "aiv_vector.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

aiv_vector_t aiv_vector_new()
{
    aiv_vector_t v = {0};

    return v;
}

void aiv_vector_init(aiv_vector_t* v, size_t item_size)
{
    v->count = 0;
    v->items = NULL;
    v->capacity = 0;
    v->item_size = item_size;
}

void aiv_vector_add(aiv_vector_t* vec, void* item)
{
    if (vec == NULL || item == NULL || vec->item_size == 0)
        return;

    if (vec->count == vec->capacity)
    {
        if (vec->capacity > SIZE_MAX / 2)
        {
            fprintf(stderr, "Vector capacity overflow\n");
            abort();
        }

        size_t new_capacity =
            vec->capacity == 0 ? 8 : vec->capacity * 2;

        if (new_capacity > SIZE_MAX / vec->item_size)
        {
            fprintf(stderr, "Vector size overflow\n");
            abort();
        }

        void* new_items = realloc(
            vec->items,
            new_capacity * vec->item_size
        );

        if (new_items == NULL)
        {
            fprintf(stderr, "Vector allocation failed\n");
            abort();
        }

        vec->items = new_items;
        vec->capacity = new_capacity;
    }

    uint8_t* destination =
        (uint8_t*)vec->items +
        vec->count * vec->item_size;

    memcpy(destination, item, vec->item_size);

    vec->count++;
}

void* aiv_vector_at(aiv_vector_t* vec, size_t index)
{
    if (vec == NULL || index >= vec->count)
        return NULL;

    return (uint8_t*)vec->items +
           index * vec->item_size;
}

void aiv_vector_sort_bubble(
    aiv_vector_t* vec,
    int (*comparator)(void*, void*)
)
{
    if (vec == NULL || comparator == NULL || vec->count < 2)
        return;

    void* temp = malloc(vec->item_size);

    if (temp == NULL)
    {
        fprintf(stderr, "Vector allocation failed\n");
        abort();
    }

    for (size_t i = 0; i < vec->count; i++)
    {
        for (size_t j = i + 1; j < vec->count; j++)
        {
            void* item_i = aiv_vector_at(vec, i);
            void* item_j = aiv_vector_at(vec, j);

            if (comparator(item_i, item_j) > 0)
            {
                memcpy(temp, item_i, vec->item_size);
                memcpy(item_i, item_j, vec->item_size);
                memcpy(item_j, temp, vec->item_size);
            }
        }
    }

    free(temp);
}

void aiv_vector_destroy(aiv_vector_t* vec)
{
    if (vec == NULL)
        return;

    free(vec->items);

    vec->items = NULL;
    vec->count = 0;
    vec->capacity = 0;
    vec->item_size = 0;
}