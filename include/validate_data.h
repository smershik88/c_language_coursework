#ifndef VALIDATE_DATA_H
#define VALIDATE_DATA_H

#include <stdbool.h>
#include <stdint.h>

/// @brief Проверяет находится ли значение в диапазоне [from; to]
/// @param value Знчение
/// @param from Начало диапазона
/// @param to Конец диапазона
/// @return Результат, true - успех, false - ошибка
static inline bool is_in_range(int32_t value, int32_t from, int32_t to);

/// @brief Валидация значения года
/// @param y Год
/// @return Результат, true - успех, false - ошибка
bool validate_year(uint16_t y);

/// @brief Валидация значения месяца
/// @param m Месяц
/// @return Результат, true - успех, false - ошибка
bool validate_month(uint8_t m);

/// @brief Валидация значения даты
/// @param year Год
/// @param month Месяц
/// @param day День
/// @return Результат, true - успех, false - ошибка
bool validate_date(uint16_t year, uint8_t month, uint8_t day);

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

static inline bool is_in_range(int32_t value, int32_t from, int32_t to)
{
    return value >= from && value <= to;
}

#endif
