#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <stdbool.h>
#include <stdint.h>

// Generic-макрос для функции преобразования строки в другой тип
#define conv_string_to(string, other_type_ptr)                                                     \
    _Generic((*(other_type_ptr)),                                                                  \
        uint16_t: conv_string_to_uint16,                                                           \
        uint8_t: conv_string_to_uint8,                                                             \
        int8_t: conv_string_to_int8)(string, other_type_ptr)

/// @brief Преобразование строки в число типа long
/// @param string Строка
/// @param long_ptr Число
/// @return Результат, true - успех, false - ошибка
bool conv_string_to_long(const char *string, long *long_ptr);

/// @brief Преобразование строки в число типа uint16_t
/// @param string Строка
/// @param uint16_ptr Число
/// @return Результат, true - успех, false - ошибка
bool conv_string_to_uint16(const char *string, uint16_t *uint16_ptr);

/// @brief Преобразование строки в число типа uint8_t
/// @param string Строка
/// @param uint8_ptr Число
/// @return Результат, true - успех, false - ошибка
bool conv_string_to_uint8(const char *string, uint8_t *uint8_ptr);

/// @brief Преобразование строки в число типа int8_t
/// @param string Строка
/// @param int8_ptr Число
/// @return Результат, true - успех, false - ошибка
bool conv_string_to_int8(const char *string, int8_t *int8_ptr);

#endif
