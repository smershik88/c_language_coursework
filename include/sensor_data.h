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
} SensorRecord_t;

/// @brief Структура - динамический массив записей с датчика
typedef struct
{
    SensorRecord_t *data;
    size_t size;     /* сколько записей уже добавлено */
    size_t capacity; /* сколько поместится до реаллокации */
} SensorArray_t;

/// @brief Инициализации динамического массива SensorArray_t
/// @param arr Массив
/// @param initial_capacity Размер массива
/// @return Результат, true - успех, false - ошибка
bool array_init(SensorArray_t *arr, size_t initial_capacity);

/// @brief Добавление записи в динамический массив
/// @param arr Массив
/// @param rec Запись
/// @return Результат, true - успех, false - ошибка
bool array_push(SensorArray_t *arr, const SensorRecord_t *rec);

/// @brief Освобождение памяти динамичекого массива
/// @param arr Массив
void array_free(SensorArray_t *arr);

#endif