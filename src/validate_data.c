#include "validate_data.h"
#include <stdbool.h>
#include <stdint.h>

/// @brief Проверяет находится ли значение в диапазоне [from; to]
/// @param value Знчение
/// @param from Начало диапазона
/// @param to Конец диапазона
/// @return Результат, true - успех, false - ошибка
static bool is_in_range(int32_t value, int32_t from, int32_t to);

bool validate_year(uint16_t y)
{
    return is_in_range(y, YEAR_MIN, YEAR_MAX);
}

bool validate_month(uint8_t m)
{
    return is_in_range(m, MONTH_MIN, MONTH_MAX);
}

bool validate_day(uint8_t d)
{
    return is_in_range(d, DAY_MIN, DAY_MAX);
}

bool validate_hour(uint8_t h)
{
    return is_in_range(h, HOUR_MIN, HOUR_MAX);
}

bool validate_minute(uint8_t m)
{
    return is_in_range(m, MINUTE_MIN, MINUTE_MAX);
}

bool validate_temperature(int8_t t)
{
    return is_in_range(t, TEMP_MIN, TEMP_MAX);
}

static bool is_in_range(int32_t value, int32_t from, int32_t to)
{
    return value >= from && value <= to;
}