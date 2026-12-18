#include "sensor_data.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

bool array_init(sensor_array_t *arr, size_t initial_capacity)
{
    if (arr == NULL)
    {
        return false;
    }

    // Обнуление
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;

    if (initial_capacity == 0)
    {
        return true;
    }

    arr->data = malloc(sizeof(sensor_record_t) * initial_capacity);
    if (arr->data == NULL)
    {
        return false;
    }

    arr->capacity = initial_capacity;
    return true;
}

bool array_push(sensor_array_t *arr, const sensor_record_t *rec)
{
    const size_t min_capacity = 16U;

    if (arr == NULL || rec == NULL)
    {
        return false;
    }

    // Если достигнут предел вместимости
    if (arr->size == arr->capacity)
    {
        sensor_record_t *reallocated = NULL;
        size_t new_capacity = arr->capacity > 0 ? arr->capacity * 2U : min_capacity;

        // Проверка на переполнение size_t
        if (new_capacity > SIZE_MAX / sizeof *arr->data)
        {
            return false;
        }

        reallocated = realloc(arr->data, new_capacity * sizeof *arr->data);
        if (reallocated == NULL)
        {
            return false;
        }

        arr->data = reallocated;
        arr->capacity = new_capacity;
    }

    memcpy(arr->data + arr->size, rec, sizeof *rec);
    ++arr->size;

    return true;
}

void array_free(sensor_array_t *arr)
{
    free(arr->data);
    arr->size = 0;
    arr->capacity = 0;
}