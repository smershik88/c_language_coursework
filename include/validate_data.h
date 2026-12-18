#ifndef VALIDATE_DATA_H
#define VALIDATE_DATA_H

#include <stdbool.h>
#include <stdint.h>

// Ограничения величин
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
/// @param y Год
/// @return Результат, true - успех, false - ошибка
bool validate_year(uint16_t y);

/// @brief Валидация значения месяца
/// @param m Месяц
/// @return Результат, true - успех, false - ошибка
bool validate_month(uint8_t m);

/// @brief Валидация значения дня
/// @param d День
/// @return Результат, true - успех, false - ошибка
bool validate_day(uint8_t d);

/// @brief Валидация значения часа
/// @param h Час
/// @return Результат, true - успех, false - ошибка
bool validate_hour(uint8_t h);

/// @brief Валидация значения минуты
/// @param m Минута
/// @return Результат, true - успех, false - ошибка
bool validate_minute(uint8_t m);

/// @brief Валидация значения температуры
/// @param t Температура
/// @return Результат, true - успех, false - ошибка
bool validate_temperature(int8_t t);

#endif