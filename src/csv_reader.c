#include "csv_reader.h"
#include "conversions.h"
#include "errors.h"
#include "sensor_data.h"
#include "validate_data.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

bool csv_parse_line(const char *line, sensor_record_t *out)
{
    enum
    {
        YEAR_BUFFER_SIZE = sizeof "2026",
        MONTH_BUFFER_SIZE = sizeof "12",
        DAY_BUFFER_SIZE = sizeof "31",
        HOUR_BUFFER_SIZE = sizeof "23",
        MINUTE_BUFFER_SIZE = sizeof "59",
        TEMP_BUFFER_SIZE = sizeof "-99",
        FIELDS_NUMBER = 6
    };

    if (line == NULL || out == NULL)
    {
        return false;
    }

    char year_string[YEAR_BUFFER_SIZE] = {0};
    char month_string[MONTH_BUFFER_SIZE] = {0};
    char day_string[DAY_BUFFER_SIZE] = {0};
    char hour_string[HOUR_BUFFER_SIZE] = {0};
    char minute_string[MINUTE_BUFFER_SIZE] = {0};
    char temp_string[TEMP_BUFFER_SIZE] = {0};
    char tmp_line_buffer[CSV_LINE_BUFFER_SIZE] = {0};
    sensor_record_t record_tmp = {0};

    memcpy(tmp_line_buffer, line, strlen(line) + 1U);
    size_t newline_char_index = strcspn(tmp_line_buffer, "\r\n");

    if (newline_char_index < CSV_LINE_BUFFER_SIZE - 2U)
    {
        tmp_line_buffer[newline_char_index] = '\0';
    }

    size_t tmp_line_length = strlen(tmp_line_buffer);

    int consumed = 0;
    int parsed = sscanf(tmp_line_buffer, "%s;%s;%s;%s;%s;%s%n", year_string, month_string,
                        day_string, hour_string, minute_string, temp_string, &consumed);

    // Если распарсили не все поля
    if (parsed != FIELDS_NUMBER)
    {
        return false;
    }
    // Если есть лишние символы
    if ((size_t)consumed != tmp_line_length)
    {
        return false;
    }

    // Преобразование строк-значений полей в соответствующие типы
    if (!conv_string_to(year_string, &record_tmp.year) ||
        !conv_string_to(month_string, &record_tmp.month) ||
        !conv_string_to(day_string, &record_tmp.day) ||
        !conv_string_to(hour_string, &record_tmp.hour) ||
        !conv_string_to(minute_string, &record_tmp.minute) ||
        !conv_string_to(temp_string, &record_tmp.temperature))
    {
        return false;
    }

    // Валидация значений полей
    if (!validate_year(record_tmp.year) || !validate_month(record_tmp.month) ||
        !validate_day(record_tmp.day) || !validate_hour(record_tmp.hour) ||
        !validate_temperature(record_tmp.temperature))
    {
        return false;
    }

    *out = record_tmp;

    return true;
}

csv_read_result_t csv_read_file(const char *path, sensor_array_t *out)
{
    const char *header_prefix = "YEAR;";
    const size_t header_prefix_length = strlen(header_prefix);

    FILE *f = fopen(path, "r");
    if (!f)
    {
        errors_report_file(path, "ERROR: %s", CSV_MSG_ERR_OPEN);
        return CSV_ERR_OPEN;
    }

    sensor_array_t sensor_array_tmp;
    array_init(&sensor_array_tmp, 1024);

    char line[CSV_LINE_BUFFER_SIZE];
    size_t line_number = 0;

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
            errors_report(path, line_number, "ERROR: %s", CSV_MSG_ERR_INVALID_LINE);
            continue;
        }

        // Если добавить запись в массив не удалось - выход из функции с ошибкой
        if (!array_push(&sensor_array_tmp, &record))
        {
            errors_report_file(path, "ERROR: %s", CSV_MSG_ERR_MEMORY);
            array_free(&sensor_array_tmp);
            (void)fclose(f);
            return CSV_ERR_MEMORY;
        }
    }

    if (ferror(f))
    {
        errors_report_file(path, "ERROR: %s", CSV_MSG_ERR_IO);
        (void)fclose(f);
        return CSV_ERR_IO;
    }

    (void)fclose(f);
    *out = sensor_array_tmp;
    return CSV_OK;
}