#include "temp_stats.h"
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

void ts_compute_stats(const sensor_array_t *arr, monthly_stats_t months[12], yearly_stats_t *year)
{
    int32_t month_sum[12] = {0};
    uint32_t month_records_count[12] = {0};
    int8_t month_min[12] = {0};
    int8_t month_max[12] = {0};
    bool month_is_init[12] = {false};

    int32_t year_sum = 0;
    uint32_t year_records_count = 0;
    int8_t year_min = 0;
    int8_t year_max = 0;
    bool year_is_init = false;

    // Проход по всем записям в массиве данных
    for (size_t i = 0; i < arr->size; ++i)
    {
        const sensor_record_t *record = &arr->data[i];
        uint8_t month_index = record->month - 1;

        if (month_index > 11)
        {
            continue;
        }

        month_sum[month_index] += record->temperature;
        ++month_records_count[month_index];

        if (!month_is_init[month_index])
        {
            month_min[month_index] = month_max[month_index] = record->temperature;
            month_is_init[month_index] = true;
        }
        else
        {
            if (record->temperature < month_min[month_index])
            {
                month_min[month_index] = record->temperature;
            }
            if (record->temperature > month_max[month_index])
            {
                month_max[month_index] = record->temperature;
            }
        }

        year_sum += record->temperature;
        year_records_count++;
        if (!year_is_init)
        {
            year_min = year_max = record->temperature;
            year_is_init = true;
        }
        else
        {
            if (record->temperature < year_min)
            {
                year_min = record->temperature;
            }
            if (record->temperature > year_max)
            {
                year_max = record->temperature;
            }
        }
    }

    // Для каждого месяца
    for (uint8_t m = 0; m < 12; ++m)
    {
        months[m].month = m + 1U;
        months[m].count = month_records_count[m];
        if (month_records_count[m] > 0)
        {
            months[m].avg = (double)month_sum[m] / month_records_count[m];
            months[m].min = month_min[m];
            months[m].max = month_max[m];
            months[m].has_data = true;
        }
        else
        {
            months[m].has_data = false;
        }
    }

    // Для года
    year->count = year_records_count;
    if (year_records_count > 0)
    {
        year->avg = (double)year_sum / year_records_count;
        year->min = year_min;
        year->max = year_max;
        year->has_data = true;
    }
    else
    {
        year->has_data = false;
    }
}

void ts_print_month(const monthly_stats_t *m)
{
    if (!m->has_data)
    {
        printf("Month %2" PRIu8 ": no data\n", m->month);
        return;
    }

    printf("Month %2" PRIu8 ":\tavg = %6.2lf  min = %3" PRId8 "  max = %3" PRId8
           "  (records: %" PRIu32 ")\n",
           m->month, m->avg, m->min, m->max, m->count);
}

void ts_print_year(const yearly_stats_t *y)
{
    if (!y->has_data)
    {
        printf("Year: no data\n");
        return;
    }

    printf("Year:\t\tavg = %6.2lf  min = %3" PRId8 "  max = %3" PRId8 "  (records: %" PRIu32 ")\n",
           y->avg, y->min, y->max, y->count);
}