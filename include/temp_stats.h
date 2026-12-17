#ifndef TEMP_STATS_H
#define TEMP_STATS_H

#include "sensor_data.h"
#include <stdbool.h>
#include <stdint.h>

/// @brief Структура для хранения статистики за месяц
typedef struct
{
    uint8_t month; /* 1..12 */
    uint32_t count;
    double avg;
    int8_t min;
    int8_t max;
    bool has_data; /* false — за месяц нет записей */
} MonthlyStats_t;

/// @brief Структура для хранения статистики за год
typedef struct
{
    uint32_t count;
    double avg;
    int8_t min;
    int8_t max;
    bool has_data;
} YearlyStats_t;

/// @brief Считает статистику по всем месяцам и за год
/// @param arr Массив данных
/// @param months Массив из 12 элементов - заполняется статистикой за месяцы,
/// если за месяц записей нет, has_data = 0, остальные поля не определены
/// @param year Статистика за год
void ts_compute_stats(const SensorArray_t *arr, MonthlyStats_t months[12], YearlyStats_t *year);

/// @brief Печать одной строки статистики месяца
/// @param m Статистика за месяц
void ts_print_month(const MonthlyStats_t *m);

/// @brief Печать годовой статистики (три строки)
/// @param y Статистика за год
void ts_print_year(const YearlyStats_t *y);

#endif