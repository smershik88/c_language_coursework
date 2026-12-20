#include "conversions.h"
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define CONV_DEC_RADIX 10

bool conv_string_to_uint16(const char *string, uint16_t *uint16_ptr)
{
    if (string == NULL || uint16_ptr == NULL)
    {
        return false;
    }

    char *endptr;
    errno = 0; // Обязательно сбрасываем перед вызовом

    long value = strtol(string, &endptr, CONV_DEC_RADIX);

    // Если строка не преобразовалась в число полностью или входит в допустимый диапазон
    if (endptr == string || *endptr != '\0' ||
        (errno == ERANGE && (value == LONG_MAX || value == LONG_MIN)) || value > UINT16_MAX ||
        value < 0)
    {
        return false;
    }

    *uint16_ptr = (uint16_t)value;
    return true;
}

bool conv_string_to_uint8(const char *string, uint8_t *uint8_ptr)
{
    if (string == NULL || uint8_ptr == NULL)
    {
        return false;
    }

    char *endptr;
    errno = 0; // Обязательно сбрасываем перед вызовом

    long value = strtol(string, &endptr, CONV_DEC_RADIX);

    // Если строка не преобразовалась в число полностью или входит в допустимый диапазон
    if (endptr == string || *endptr != '\0' ||
        (errno == ERANGE && (value == LONG_MAX || value == LONG_MIN)) || value > UINT8_MAX ||
        value < 0)
    {
        return false;
    }

    *uint8_ptr = (uint8_t)value;
    return true;
}

bool conv_string_to_int8(const char *string, int8_t *int8_ptr)
{
    if (string == NULL || int8_ptr == NULL)
    {
        return false;
    }

    char *endptr;
    errno = 0; // Обязательно сбрасываем перед вызовом

    long value = strtol(string, &endptr, CONV_DEC_RADIX);

    // Если строка не преобразовалась в число полностью или входит в допустимый диапазон
    if (endptr == string || *endptr != '\0' ||
        (errno == ERANGE && (value == LONG_MAX || value == LONG_MIN)) || value > INT8_MAX ||
        value < INT8_MIN)
    {
        return false;
    }

    *int8_ptr = (int8_t)value;
    return true;
}