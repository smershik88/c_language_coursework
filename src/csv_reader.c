#include "csv_reader.h"
#include "conversions.h"
#include "errors.h"
#include "sensor_data.h"
#include "validate_data.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CSV_FIELDS_NUMBER 6U

// Максимальные длины строковых представлений значений
#define CSV_YEAR_FIELD_MAX_LEN 4   // strlen("2026")
#define CSV_MONTH_FIELD_MAX_LEN 2  // strlen("12")
#define CSV_DAY_FIELD_MAX_LEN 2    // strlen("31")
#define CSV_HOUR_FIELD_MAX_LEN 2   // strlen("23")
#define CSV_MINUTE_FIELD_MAX_LEN 2 // strlen("59")
#define CSV_TEMP_FIELD_MAX_LEN 3   // strlen("-99")

// Размеры буферов для строковых представлений значений
#define CSV_YEAR_BUFFER_SIZE (CSV_YEAR_FIELD_MAX_LEN + 1U)
#define CSV_MONTH_BUFFER_SIZE (CSV_MONTH_FIELD_MAX_LEN + 1U)
#define CSV_DAY_BUFFER_SIZE (CSV_DAY_FIELD_MAX_LEN + 1U)
#define CSV_HOUR_BUFFER_SIZE (CSV_HOUR_FIELD_MAX_LEN + 1U)
#define CSV_MINUTE_BUFFER_SIZE (CSV_MINUTE_FIELD_MAX_LEN + 1U)
#define CSV_TEMP_BUFFER_SIZE (CSV_TEMP_FIELD_MAX_LEN + 1U)

#define CSV_LINE_BUFFER_SIZE 128U

// Сообщения
#define CSV_MSG_ERR_IO "File reading error!"
#define CSV_MSG_ERR_DATA_PUSH "The record could not be pushed to the data!"
#define CSV_MSG_ERR_OPEN "File opening error!"
#define CSV_MSG_ERR_INVALID_LINE "Invalid data string!"

/// @brief Результаты чтения одной физической строки CSV-файла
typedef enum
{
    CSV_LINE_READ_ERROR = -2,    // Ошибка чтения файла
    CSV_LINE_READ_TOO_LONG = -1, // Строка превышает размер буфера
    CSV_LINE_READ_EOF = 0,       // Конец файла
    CSV_LINE_READ_OK = 1         // Строка прочитана
} csv_line_read_result_t;

/// @brief Читает одну физическую строку из файла
/// @param file Файловый поток
/// @param buffer Буфер для строки
/// @param buffer_size Размер буфера
/// @return Результат чтения
static csv_line_read_result_t csv_read_physical_line(FILE *file, char *buffer, size_t buffer_size)
{
    if (file == NULL || buffer == NULL || buffer_size < 2U)
    {
        return CSV_LINE_READ_ERROR;
    }

    size_t length = 0;
    bool too_long = false;
    bool got_character = false;

    int ch;

    while ((ch = fgetc(file)) != EOF)
    {
        // Символ прочитан, значит не конец файла
        got_character = true;

        // Если символ это перенос строки - конец физической строки
        if (ch == '\n')
        {
            break;
        }

        // Если в буфере достаточно место для символа - сохраняем его
        if (length < buffer_size - 1U)
        {
            buffer[length] = (char)ch;
            ++length;
        }
        else
        {
            // Буфер заполнен. Дальнейшее чтение строки без сохранения символов в буфер
            too_long = true;
        }
    }

    // Если произошла ошибка чтения файла - возвращаем ошибку
    if (ferror(file))
    {
        return CSV_LINE_READ_ERROR;
    }

    // Если прочитанного символа нет - значит результат getc был равен EOF, это конец файла
    if (!got_character)
    {
        return CSV_LINE_READ_EOF;
    }

    // Завершение сохраненной части строки
    buffer[length] = '\0';

    return too_long ? CSV_LINE_READ_TOO_LONG : CSV_LINE_READ_OK;
}

bool csv_parse_line(const char *line, sensor_record_t *sensor_record_out)
{
    if (line == NULL || sensor_record_out == NULL)
    {
        return false;
    }

    size_t line_length = strlen(line);

    // Если переданная строка превышает допустимую длину - ошибка
    if (line_length >= CSV_LINE_BUFFER_SIZE)
    {
        return false;
    }

    char year_string[CSV_YEAR_BUFFER_SIZE] = {0};
    char month_string[CSV_MONTH_BUFFER_SIZE] = {0};
    char day_string[CSV_DAY_BUFFER_SIZE] = {0};
    char hour_string[CSV_HOUR_BUFFER_SIZE] = {0};
    char minute_string[CSV_MINUTE_BUFFER_SIZE] = {0};
    char temp_string[CSV_TEMP_BUFFER_SIZE] = {0};
    char tmp_line_buffer[CSV_LINE_BUFFER_SIZE] = {0};
    sensor_record_t sensor_record_tmp = {0};

    memcpy(tmp_line_buffer, line, strlen(line) + 1U);

    // Определяем фактическую длину строки в буфере после копирования
    size_t tmp_line_length = strlen(tmp_line_buffer);

    // Идем с конца строки и удаляем символы окончания строки
    while (tmp_line_length > 0U && (tmp_line_buffer[tmp_line_length - 1U] == '\r' ||
                                    tmp_line_buffer[tmp_line_length - 1U] == '\n'))
    {
        tmp_line_buffer[--tmp_line_length] = '\0';
    }

    // Если внутри строки остались символы перевода строки,
    // значит строка содержит некорректные данные
    if (strpbrk(tmp_line_buffer, "\r\n") != NULL)
    {
        return false;
    }

    // Определяем фактическую длину строки после удаления символов окончания строки
    tmp_line_length = strlen(tmp_line_buffer);

    int consumed = 0;
    int parsed = sscanf(
        tmp_line_buffer,
        " %" STR(CSV_YEAR_FIELD_MAX_LEN) "[^;]; %" STR(CSV_MONTH_FIELD_MAX_LEN) "[^;]; %" STR(CSV_DAY_FIELD_MAX_LEN) "[^;]; %" STR(
            CSV_HOUR_FIELD_MAX_LEN) "[^;]; %" STR(CSV_MINUTE_FIELD_MAX_LEN) "[^;]; %" STR(CSV_TEMP_FIELD_MAX_LEN) "s%n",
        year_string, month_string, day_string, hour_string, minute_string, temp_string, &consumed);

    // Если распарсили не все поля
    if (parsed != CSV_FIELDS_NUMBER)
    {
        return false;
    }
    // Если есть лишние символы
    if ((size_t)consumed != tmp_line_length)
    {
        return false;
    }

    // Преобразование строк-значений полей в соответствующие типы
    if (!conv_string_to(year_string, &sensor_record_tmp.year) ||
        !conv_string_to(month_string, &sensor_record_tmp.month) ||
        !conv_string_to(day_string, &sensor_record_tmp.day) ||
        !conv_string_to(hour_string, &sensor_record_tmp.hour) ||
        !conv_string_to(minute_string, &sensor_record_tmp.minute) ||
        !conv_string_to(temp_string, &sensor_record_tmp.temperature))
    {
        return false;
    }

    // Валидация значений полей
    if (!validate_date(sensor_record_tmp.year, sensor_record_tmp.month, sensor_record_tmp.day) ||
        !validate_hour(sensor_record_tmp.hour) || !validate_minute(sensor_record_tmp.minute) ||
        !validate_temperature(sensor_record_tmp.temperature))
    {
        return false;
    }

    *sensor_record_out = sensor_record_tmp;

    return true;
}

csv_read_result_t csv_read_file(const char *path, sensor_data_t *sensor_data_out, bool verbose,
                                csv_parse_stats_t *stats_out)
{
    if (path == NULL || sensor_data_out == NULL || stats_out == NULL)
    {
        return CSV_ERR_OTHER;
    }

    // Обнуление статистики разбора CSV-файла
    *stats_out = (csv_parse_stats_t){0};

    const char *header_prefix = "YEAR;";
    const size_t header_prefix_length = strlen(header_prefix);

    FILE *f = fopen(path, "r");
    if (!f)
    {
        errors_report_file_line(path, "ERROR: %s", CSV_MSG_ERR_OPEN);
        return CSV_ERR_OPEN;
    }

    // Если переданный массив данных не пуст - очистка
    if (sensor_data_size(sensor_data_out) != 0)
    {
        sensor_data_clear(sensor_data_out);
    }

    char line[CSV_LINE_BUFFER_SIZE];
    size_t line_number = 0;

    while (true)
    {
        // Чтение одной физической строки из файла
        csv_line_read_result_t read_result = csv_read_physical_line(f, line, sizeof line);

        // Если конец файла
        if (read_result == CSV_LINE_READ_EOF)
        {
            break;
        }

        // Если ошибка чтения файла
        if (read_result == CSV_LINE_READ_ERROR)
        {
            errors_report_file_line(path, "ERROR: %s", CSV_MSG_ERR_IO);
            sensor_data_clear(sensor_data_out);
            (void)fclose(f);
            return CSV_ERR_IO;
        }

        ++line_number;

        // Если на первой строке находится заголовок — пропускаем его
        if (line_number == 1 && strncmp(line, header_prefix, header_prefix_length) == 0)
        {
            continue;
        }

        // Если физическая строка слишком длинная — считаем её одной ошибочной записью
        if (read_result == CSV_LINE_READ_TOO_LONG)
        {
            ++stats_out->invalid_records;

            if (verbose)
            {
                errors_report_file(path, line_number, "ERROR: %s", CSV_MSG_ERR_INVALID_LINE);
            }

            continue;
        }

        sensor_record_t record = {0};

        // Если парсинг CSV-строки оказался неудачен — пропускаем ее
        if (!csv_parse_line(line, &record))
        {
            ++stats_out->invalid_records;

            if (verbose)
            {
                errors_report_file(path, line_number, "ERROR: %s", CSV_MSG_ERR_INVALID_LINE);
            }

            continue;
        }

        // Добавляем корректную запись в массив
        if (!sensor_data_push(sensor_data_out, record))
        {
            errors_report("ERROR: %s", CSV_MSG_ERR_DATA_PUSH);
            sensor_data_clear(sensor_data_out);
            (void)fclose(f);
            return CSV_ERR_DATA_PUSH;
        }

        ++stats_out->valid_records;
    }

    // Если включен режим verbose и есть невалидные записи, выводим пустую строку для разделения
    if (verbose && stats_out->invalid_records != 0)
    {
        (void)fputs("\n", stderr);
    }

    (void)fclose(f);
    return CSV_OK;
}

/// @brief Вывод статистики разбора CSV-файла
void csv_print_parse_stats(const csv_parse_stats_t *stats)
{
    if (stats == NULL)
    {
        return;
    }

    printf("CSV parsing statistics:\n");
    printf("  Valid records: %zu\n", stats->valid_records);
    printf("  Invalid records: %zu\n\n", stats->invalid_records);
}
