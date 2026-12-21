#include "validate_data.h"

#include <stdbool.h>
#include <stdint.h>

// Ограничения величин
#define VALID_YEAR_MIN 1900U
#define VALID_YEAR_MAX 2100U
#define VALID_MONTH_MIN 1U
#define VALID_MONTH_MAX 12U
#define VALID_DAY_MIN 1U
#define VALID_HOUR_MIN 0U
#define VALID_HOUR_MAX 23U
#define VALID_MINUTE_MIN 0U
#define VALID_MINUTE_MAX 59U
#define VALID_TEMP_MIN (-99)
#define VALID_TEMP_MAX 99

// Значения для расчета високосного года
#define VALID_LEAP_FEBRUARY_DAYS 29U
#define VALID_LEAP_YEAR_DIVISOR 4U
#define VALID_CENTURY_YEAR_DIVISOR 100U
#define VALID_QUAD_CENTURY_DIVISOR 400U

#define VALID_MONTH_TO_INDEX_OFFSET 1U
#define VALID_MONTH_COUNT 12U
#define VALID_MONTH_FEBRUARY 2U

bool validate_year(uint16_t y)
{
    return is_in_range(y, VALID_YEAR_MIN, VALID_YEAR_MAX);
}

bool validate_month(uint8_t m)
{
    return is_in_range(m, VALID_MONTH_MIN, VALID_MONTH_MAX);
}

bool validate_date(uint16_t year, uint8_t month, uint8_t day)
{
    // Если год или месяц невалидны
    if (!validate_year(year) || !validate_month(month))
    {
        return false;
    }

    static const uint8_t days_in_month[VALID_MONTH_COUNT] = {31, 28, 31, 30, 31, 30,
                                                             31, 31, 30, 31, 30, 31};

    uint8_t max_day = days_in_month[month - VALID_MONTH_TO_INDEX_OFFSET];

    // Проверка високосного года
    bool is_leap_year =
        (year % VALID_QUAD_CENTURY_DIVISOR == 0U) ||
        ((year % VALID_LEAP_YEAR_DIVISOR == 0U) && (year % VALID_CENTURY_YEAR_DIVISOR != 0U));

    if (month == VALID_MONTH_FEBRUARY && is_leap_year)
    {
        max_day = VALID_LEAP_FEBRUARY_DAYS;
    }

    return day >= VALID_DAY_MIN && day <= max_day;
}

bool validate_hour(uint8_t h)
{
    return is_in_range(h, VALID_HOUR_MIN, VALID_HOUR_MAX);
}

bool validate_minute(uint8_t m)
{
    return is_in_range(m, VALID_MINUTE_MIN, VALID_MINUTE_MAX);
}

bool validate_temperature(int8_t t)
{
    return is_in_range(t, VALID_TEMP_MIN, VALID_TEMP_MAX);
}
