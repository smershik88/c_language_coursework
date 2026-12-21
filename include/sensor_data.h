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

/// @brief Структура-динамический массив записей с датчика, неполное объявление, его реализация
/// скрыта в .c файле, работа со структурой только по указателю и через интерфейс функций
typedef struct sensor_data_t sensor_data_t;

/// @brief Создание динамического массива данных
/// @param initial_capacity Начальная вместимость
/// @return Результат, указатель на созданный массив данных, в случае ошибки - NULL
sensor_data_t *sensor_data_create(size_t initial_capacity);

/// @brief Уничтожение динамического массива данных
/// @param sensor_data Массив
void sensor_data_destroy(sensor_data_t *sensor_data);

/// @brief Добавление записи в конец (при необходимости расширяет массив)
/// @param sensor_data Массив
/// @param sensor_record Одна запись
/// @return Результат, true - успех, false - ошибка
bool sensor_data_push(sensor_data_t *sensor_data, sensor_record_t sensor_record);

/// @brief Получение количества элементов
/// @param sensor_data Массив
/// @return Размер массива
size_t sensor_data_size(const sensor_data_t *sensor_data);

/// @brief Получение текущей вместимости
/// @param sensor_data Массив
/// @return Вместимость массива
size_t sensor_data_capacity(const sensor_data_t *sensor_data);

/// @brief Доступ к элементу по индексу (только для чтения)
/// @param sensor_data Массив
/// @param index Индекс элемента
/// @return Одна запись, только для чтения
const sensor_record_t *sensor_data_get(const sensor_data_t *sensor_data, size_t index);

/// @brief Очистка массива (обнуляет размер, но сохраняет выделенную память)
/// @param sensor_data
void sensor_data_clear(sensor_data_t *sensor_data);

#endif
