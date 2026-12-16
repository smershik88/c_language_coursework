#include "validate_data.h"
#include <stdbool.h>
#include <stdint.h>

/// @brief Проверяет находится ли значение в диапазоне [from; to]
/// @param value Знчение
/// @param from Начало диапазона
/// @param to Конец диапазона
/// @return Результат, true - успех, false - ошибка
static bool is_in_range(int32_t value, int32_t from, int32_t to);

bool validate_year(uint16_t year)
{
    return is_in_range(year, YEAR_MIN, YEAR_MAX);
}

bool validate_month(uint8_t month)
{
    return is_in_range(month, MONTH_MIN, MONTH_MAX);
}

bool validate_day(uint8_t day)
{
    return is_in_range(day, DAY_MIN, DAY_MAX);
}

bool validate_hour(uint8_t hour)
{
    return is_in_range(hour, HOUR_MIN, HOUR_MAX);
}

bool validate_minute(uint8_t minute)
{
    return is_in_range(minute, MINUTE_MIN, MINUTE_MAX);
}

bool validate_temperature(int8_t temperature)
{
    return is_in_range(temperature, TEMP_MIN, TEMP_MAX);
}

static bool is_in_range(int32_t value, int32_t from, int32_t to)
{
    return value >= from && value <= to;
}