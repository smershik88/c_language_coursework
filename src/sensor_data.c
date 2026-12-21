#include "sensor_data.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define SENSOR_DATA_DEFAULT_CAPACITY 16

// Скрытая реализация структуры динамического массива
struct sensor_data_t
{
    sensor_record_t *data;
    size_t size;     /* сколько записей уже добавлено */
    size_t capacity; /* сколько поместится до реаллокации */
};

/// @brief Расширяет вместимость динамического массива
/// @param sensor_data Массив
/// @return Результат, true - успех, false - ошибка
static bool sensor_data_grow(sensor_data_t *sensor_data)
{
    size_t new_capacity =
        (sensor_data->capacity == 0) ? SENSOR_DATA_DEFAULT_CAPACITY : sensor_data->capacity * 2;

    // Защита от целочисленного переполнения при умножении в realloc далее
    if (new_capacity < sensor_data->capacity || new_capacity > SIZE_MAX / sizeof *sensor_data->data)
    {
        return false;
    }

    sensor_record_t *new_data =
        realloc(sensor_data->data, new_capacity * sizeof *sensor_data->data);
    if (new_data == NULL)
    {
        return false;
    }

    sensor_data->data = new_data;
    sensor_data->capacity = new_capacity;
    return true;
}

sensor_data_t *sensor_data_create(size_t initial_capacity)
{
    sensor_data_t *sensor_data = malloc(sizeof(*sensor_data));
    if (sensor_data == NULL)
    {
        return NULL;
    }

    sensor_data->data = NULL;
    sensor_data->size = 0;
    sensor_data->capacity = 0;

    if (initial_capacity > 0)
    {
        // Защита от целочисленного переполнения при умножении в malloc далее
        if (initial_capacity > SIZE_MAX / sizeof *sensor_data->data)
        {
            free(sensor_data);
            return NULL;
        }

        sensor_data->data = malloc(initial_capacity * sizeof *sensor_data->data);
        if (sensor_data->data == NULL)
        {
            free(sensor_data);
            return NULL;
        }

        sensor_data->capacity = initial_capacity;
    }

    return sensor_data;
}

void sensor_data_destroy(sensor_data_t *sensor_data)
{
    if (!sensor_data)
    {
        return;
    }

    free(sensor_data->data);
    free(sensor_data);
}

bool sensor_data_push(sensor_data_t *sensor_data, sensor_record_t sensor_record)
{
    if (!sensor_data)
    {
        return false;
    }

    // Если место в динамическом массиве закончилось - расширение вместимости
    if (sensor_data->size >= sensor_data->capacity)
    {
        if (!sensor_data_grow(sensor_data))
        {
            return false;
        }
    }

    sensor_data->data[sensor_data->size] = sensor_record;
    sensor_data->size++;

    return true;
}

size_t sensor_data_size(const sensor_data_t *sensor_data)
{
    return sensor_data != NULL ? sensor_data->size : 0;
}

size_t sensor_data_capacity(const sensor_data_t *sensor_data)
{
    return sensor_data != NULL ? sensor_data->capacity : 0;
}

const sensor_record_t *sensor_data_get(const sensor_data_t *sensor_data, size_t index)
{
    // Если указатель на массив == NULL или индекс элемента за пределами размера массива
    if (sensor_data == NULL || index >= sensor_data->size)
    {
        return NULL;
    }
    return &sensor_data->data[index];
}

void sensor_data_clear(sensor_data_t *sensor_data)
{
    if (sensor_data != NULL)
    {
        sensor_data->size = 0;
    }
}
