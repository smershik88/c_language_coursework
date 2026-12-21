#ifndef CSV_READER_H
#define CSV_READER_H

#include "common_utils.h"
#include "sensor_data.h"

#include <stdbool.h>
#include <stddef.h>

/// @brief Структура для хранения статистики разбора CSV-файла
typedef struct
{
    size_t valid_records;   // Количество успешно разобранных записей
    size_t invalid_records; // Количество неудачно разобранных записей
} csv_parse_stats_t;

/// @brief Перечисление кодов возврата чтения CSV-файла
typedef enum
{
    CSV_ERR_IO = -4,   // Ошибка чтения
    CSV_ERR_DATA_PUSH, // Ошибка при добавлении записи в данные
    CSV_ERR_OPEN,      // Ошибка при открытии файла
    CSV_ERR_OTHER,     // Иная ошибка
    CSV_OK             // Успех
} csv_read_result_t;

/// @brief Разбор одной CSV-строки, в случае ошибки - sensor_record_out остается неизмененным
/// @param line CSV-строка
/// @param sensor_record_out Указатель на разобранную запись
/// @return Результат, true - успех, false - ошибка
bool csv_parse_line(const char *line, sensor_record_t *sensor_record_out);

/// @brief Чтение CSV-файла целиком. Заголовок пропускается, выводятся ошибки об игнорируемых
/// некорректных строках
/// @param path Путь к CSV-файлу
/// @param sensor_data_out Массив данных
/// @param verbose Флаг вывода подробной информации о невалидных данных (true - выводить, false - не
/// выводить)
/// @param stats_out Статистика разбора файла; обнуляется перед чтением
/// @return Результат, CSV_OK или один из CSV_ERR_*
csv_read_result_t csv_read_file(const char *path, sensor_data_t *sensor_data_out, bool verbose,
                                csv_parse_stats_t *stats_out);

/// @brief Вывод статистики разбора CSV-файла
/// @param stats Статистика разбора CSV-файла
void csv_print_parse_stats(const csv_parse_stats_t *stats);

#endif
