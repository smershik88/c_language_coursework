#ifndef CSV_READER_H
#define CSV_READER_H

#include "sensor_data.h"
#include <stdbool.h>

#define CSV_LINE_BUFFER_SIZE 256U
// Сообщения
#define CSV_MSG_ERR_IO "File reading error!"
#define CSV_MSG_ERR_MEMORY "Memory allocation error!"
#define CSV_MSG_ERR_OPEN "File opening error!"
#define CSV_MSG_ERR_INVALID_LINE "Invalid data string!"

/// @brief Перечисление кодов возврата чтения CSV-файла
typedef enum
{
    CSV_ERR_IO = -3, // Ошибка чтения
    CSV_ERR_MEMORY,  // Ошибка при аллокации памяти
    CSV_ERR_OPEN,    // Ошибка при открытии файла
    CSV_OK           // Успех
} csv_read_result_t;

/// @brief Разбор одной CSV-строки, в случае ошибки - out остается неизмененным
/// @param line CSV-строка
/// @param out Разобранная запись
/// @return Результат, true - успех, false - ошибка
bool csv_parse_line(const char *line, sensor_record_t *out);

/// @brief Чтение CSV-файла целиком. Заголовок пропускается, выводятся ошибки об игнорируемых
/// некорректных строках
/// @param path Путь к CSV-файлу
/// @param out Массив данных
/// @return Результат, CSV_OK или один из CSV_ERR_*
csv_read_result_t csv_read_file(const char *path, sensor_array_t *out);

#endif