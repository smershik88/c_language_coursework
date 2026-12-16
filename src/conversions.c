#include "conversions.h"
#include <stdbool.h>
#include <stdlib.h>

bool month_string_to_uint8(char *month_string, uint8_t *month)
{
    if (month_string == NULL || month == NULL)
    {
        return false;
    }

    char *endptr;
    errno = 0; // Обязательно сбрасываем перед вызовом

    long month_long = strtol(month_string, &endptr, 10);
    if (endptr == month_string || *endptr != '\0' ||
        (errno == ERANGE && (month_long == LONG_MAX || month_long == LONG_MIN)) ||
        month_long > UINT8_MAX || month_long < 0)
    {
        return false;
    }

    *month = (uint8_t)month_long;
    return true;
}