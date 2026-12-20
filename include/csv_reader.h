#ifndef CSV_READER_H
#define CSV_READER_H

#include "common_utils.h"
#include "sensor_data.h"
#include <stdbool.h>

/// @brief Перечисление кодов возврата чтения CSV-файла
typedef enum
{
    CSV_ERR_IO = -4,   // Ошибка чтения
    CSV_ERR_DATA_PUSH, // Ошибка при добавлении записи в данные
    CSV_ERR_OPEN,      // Ошибка при открытии файла
    CSV_ERR_OTHER,     // Иная ошибка
    CSV_OK             // Успех
} csv_read_result_t;

/// @brief Разбор одной CSV-строки, в случае ошибки - sensor_data_out остается неизмененным
/// @param line CSV-строка
/// @param sensor_data_out Разобранная запись
/// @return Результат, true - успех, false - ошибка
bool csv_parse_line(const char *line, sensor_record_t *sensor_record_out);

/// @brief Чтение CSV-файла целиком. Заголовок пропускается, выводятся ошибки об игнорируемых
/// некорректных строках
/// @param path Путь к CSV-файлу
/// @param sensor_data_out Массив данных
/// @return Результат, CSV_OK или один из CSV_ERR_*
csv_read_result_t csv_read_file(const char *path, sensor_data_t *sensor_data_out);

#endif