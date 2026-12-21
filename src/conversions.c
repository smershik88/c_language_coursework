#include "conversions.h"

#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define CONV_DEC_RADIX 10

bool conv_string_to_long(const char *string, long *long_ptr)
{
    if (string == NULL || long_ptr == NULL)
    {
        return false;
    }

    char *endptr = NULL;

    errno = 0;

    long value = strtol(string, &endptr, CONV_DEC_RADIX);

    // Проверяем, удалось ли преобразование всей строки
    if (endptr == string || *endptr != '\0')
    {
        return false;
    }

    // Проверяем переполнение при преобразовании в long
    if (errno == ERANGE)
    {
        return false;
    }

    *long_ptr = value;

    return true;
}

bool conv_string_to_uint16(const char *string, uint16_t *uint16_ptr)
{
    if (uint16_ptr == NULL)
    {
        return false;
    }

    long value;

    if (!conv_string_to_long(string, &value) || value < 0 || value > UINT16_MAX)
    {
        return false;
    }

    *uint16_ptr = (uint16_t)value;

    return true;
}

bool conv_string_to_uint8(const char *string, uint8_t *uint8_ptr)
{
    if (uint8_ptr == NULL)
    {
        return false;
    }

    long value;

    if (!conv_string_to_long(string, &value) || value < 0 || value > UINT8_MAX)
    {
        return false;
    }

    *uint8_ptr = (uint8_t)value;

    return true;
}

bool conv_string_to_int8(const char *string, int8_t *int8_ptr)
{
    if (int8_ptr == NULL)
    {
        return false;
    }

    long value;

    if (!conv_string_to_long(string, &value) || value < INT8_MIN || value > INT8_MAX)
    {
        return false;
    }

    *int8_ptr = (int8_t)value;

    return true;
}
