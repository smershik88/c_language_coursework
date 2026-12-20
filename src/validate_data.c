#include "validate_data.h"
#include <stdbool.h>
#include <stdint.h>

// Ограничения величин
#define VALID_YEAR_MIN 1900U
#define VALID_YEAR_MAX 2100U
#define VALID_MONTH_MIN 1U
#define VALID_MONTH_MAX 12U
#define VALID_DAY_MIN 1U
#define VALID_DAY_MAX 31U
#define VALID_HOUR_MIN 0U
#define VALID_HOUR_MAX 23U
#define VALID_MINUTE_MIN 0U
#define VALID_MINUTE_MAX 59U
#define VALID_TEMP_MIN (-99)
#define VALID_TEMP_MAX 99

bool validate_year(uint16_t y)
{
    return is_in_range(y, VALID_YEAR_MIN, VALID_YEAR_MAX);
}

bool validate_month(uint8_t m)
{
    return is_in_range(m, VALID_MONTH_MIN, VALID_MONTH_MAX);
}

bool validate_day(uint8_t d)
{
    return is_in_range(d, VALID_DAY_MIN, VALID_DAY_MAX);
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