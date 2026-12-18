#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/// @brief Структура для хранения записей с датчика температуры
typedef struct
{
    uint16_t year;
    uint8_t month, day, hour, minute;
    int8_t temperature;
} sensor_record_t;

/// @brief Структура - динамический массив записей с датчика
typedef struct
{
    sensor_record_t *data;
    size_t size;     /* сколько записей уже добавлено */
    size_t capacity; /* сколько поместится до реаллокации */
} sensor_array_t;

/// @brief Инициализации динамического массива sensor_array_t
/// @param arr Массив
/// @param initial_capacity Размер массива
/// @return Результат, true - успех, false - ошибка
bool array_init(sensor_array_t *arr, size_t initial_capacity);

/// @brief Добавление записи в динамический массив
/// @param arr Массив
/// @param rec Запись
/// @return Результат, true - успех, false - ошибка
bool array_push(sensor_array_t *arr, const sensor_record_t *rec);

/// @brief Освобождение памяти динамичекого массива
/// @param arr Массив
void array_free(sensor_array_t *arr);

#endif