#ifndef TEMP_STATS_H
#define TEMP_STATS_H

#include "sensor_data.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// Количество месяцев в статистике по месяцам (12 месяцев в 1 году)
#define TEMP_STATS_MONTHS_NUMBER 12U

/// @brief Структура для хранения статистики за месяц
typedef struct
{
    uint8_t month;
    size_t count;
    double avg;
    int8_t min;
    int8_t max;
    bool has_data;
} monthly_stats_t;

/// @brief Структура для хранения статистики за год
typedef struct
{
    size_t count;
    double avg;
    int8_t min;
    int8_t max;
    bool has_data;
} yearly_stats_t;

/// @brief Вывод заголовка таблицы
static inline void ts_print_header(void);

/// @brief Вывод подвала таблицы
static inline void ts_print_footer(void);

/// @brief Вывод строки статистики за месяц
/// @param m Статистика за месяц
static inline void ts_print_month(const monthly_stats_t *m);

/// @brief Считает статистику по всем месяцам и за год
/// @param sensor_data Массив данных
/// @param months Массив из 12 элементов - заполняется статистикой за месяцы,
/// если за месяц записей нет, has_data = 0, остальные поля не определены
/// @param year Статистика за год
void ts_compute_stats(const sensor_data_t *sensor_data,
                      monthly_stats_t months[TEMP_STATS_MONTHS_NUMBER], yearly_stats_t *year);

/// @brief Вывод статистики месяца в виде таблицы
/// @param m Статистика за месяц
void ts_print_one_month(const monthly_stats_t *m);

/// @brief Вывод статистики за все месяцы в массиве в виде таблицы
/// @param m_array Массив данных
void ts_print_all_months(const monthly_stats_t *m_array, size_t size);

/// @brief Вывод годовой статистики
/// @param y Статистика за год
void ts_print_year(const yearly_stats_t *y);

static inline void ts_print_header(void)
{
    printf("  %-3s | %-6s | %-6s | %-5s | %-5s | %-7s\n", "#", "Month", "Avg", "Min", "Max",
           "Records");
    (void)fputs("  ----+--------+--------+-------+-------+--------\n", stdout);
}

static inline void ts_print_footer(void)
{
    (void)fputs("  ----+--------+--------+-------+-------+--------\n", stdout);
}

static inline void ts_print_month(const monthly_stats_t *m)
{
    if (!m->has_data)
    {
        printf("  %-3" PRIu8 " | %6.2" PRIu8 " | no data\n", m->month - 1U, m->month);
        return;
    }
    printf("  %-3" PRIu8 " | %6.2" PRIu8 " | %6.2lf | %5" PRId8 " | %5" PRId8 " | %7zu\n",
           m->month - 1U, m->month, m->avg, m->min, m->max, m->count);
}

#endif
