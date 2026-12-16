#ifndef VALIDATE_DATA_H
#define VALIDATE_DATA_H

#include <stdbool.h>
#include <stdint.h>

// Ограничения значений данных
#define YEAR_MIN 1900U
#define YEAR_MAX 2100U
#define MONTH_MIN 1U
#define MONTH_MAX 12U
#define DAY_MIN 1U
#define DAY_MAX 31U
#define HOUR_MIN 0U
#define HOUR_MAX 23U
#define MINUTE_MIN 0U
#define MINUTE_MAX 59U
#define TEMP_MIN (-99)
#define TEMP_MAX 99

/// @brief Валидация значения года
/// @param year Год
/// @return Результат, true - успех, false - ошибка
bool validate_year(uint16_t year);

/// @brief Валидация значения месяца
/// @param year Месяц
/// @return Результат, true - успех, false - ошибка
bool validate_month(uint8_t month);

/// @brief Валидация значения дня
/// @param year День
/// @return Результат, true - успех, false - ошибка
bool validate_day(uint8_t day);

/// @brief Валидация значения часа
/// @param year Час
/// @return Результат, true - успех, false - ошибка
bool validate_hour(uint8_t hour);

/// @brief Валидация значения минуты
/// @param year Минута
/// @return Результат, true - успех, false - ошибка
bool validate_minute(uint8_t minute);

/// @brief Валидация значения температуры
/// @param year Температура
/// @return Результат, true - успех, false - ошибка
bool validate_temperature(int8_t temperature);

#endif