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
    size_t newline_char_index = strcspn(tmp_line_buffer, "\r\n");

    if (newline_char_index < CSV_LINE_BUFFER_SIZE - 2U)
    {
        tmp_line_buffer[newline_char_index] = '\0';
    }

    size_t tmp_line_length = strlen(tmp_line_buffer);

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
    if (!validate_year(sensor_record_tmp.year) || !validate_month(sensor_record_tmp.month) ||
        !validate_day(sensor_record_tmp.day) || !validate_hour(sensor_record_tmp.hour) ||
        !validate_minute(sensor_record_tmp.minute) ||
        !validate_temperature(sensor_record_tmp.temperature))
    {
        return false;
    }

    *sensor_record_out = sensor_record_tmp;

    return true;
}

csv_read_result_t csv_read_file(const char *path, sensor_data_t *sensor_data_out)
{
    if (path == NULL || sensor_data_out == NULL)
    {
        return CSV_ERR_OTHER;
    }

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

    // Читаем все строки из файла
    while (fgets(line, sizeof line, f) != NULL)
    {
        ++line_number;

        // Если заголовок: первая строка, начинается с "YEAR;" — пропустить
        if (line_number == 1 && strncmp(line, header_prefix, header_prefix_length) == 0)
        {
            continue;
        }

        sensor_record_t record = {0};

        // Если парсинг CSV-строки оказался неудачен - пропускаем ее
        if (!csv_parse_line(line, &record))
        {
            errors_report_file(path, line_number, "ERROR: %s", CSV_MSG_ERR_INVALID_LINE);
            continue;
        }

        // Если добавить запись в массив не удалось - выход из функции с ошибкой
        if (!sensor_data_push(sensor_data_out, record))
        {
            errors_report("ERROR: %s", CSV_MSG_ERR_DATA_PUSH);
            sensor_data_clear(sensor_data_out);
            (void)fclose(f);
            return CSV_ERR_DATA_PUSH;
        }
    }

    // Если в потоке была ошибка
    if (ferror(f))
    {
        errors_report_file_line(path, "ERROR: %s", CSV_MSG_ERR_IO);
        (void)fclose(f);
        return CSV_ERR_IO;
    }

    (void)fclose(f);
    return CSV_OK;
}