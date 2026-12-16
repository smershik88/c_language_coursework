#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <stdbool.h>
#include <stdint.h>

/// @brief Преобразование номера месяца из строки в uint8_t
/// @param month_string Строка номера месяца
/// @param month Номер месяца
/// @return Результат, true - успех, false - ошибка
bool month_string_to_uint8(char *month_string, uint8_t *month);

#endif