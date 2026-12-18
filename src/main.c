#include "cli_args.h"
#include "errors.h"
#include "sensor_data.h"
#include "temp_stats.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    app_config_t cfg = {.filename = NULL, .month_filter = 0, .verbose = false, .show_help = false};

    const size_t initial_capacity = 32U;
    sensor_array_t sensor_array;

    sensor_record_t records[] = {
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -5},
        {.year = 2026, .month = 10, .day = 20, .hour = 16, .minute = 10, .temperature = -10},
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = 10}};

    bool cli_parse_result = cli_parse(argc, argv, &cfg);

    if (!cli_parse_result)
    {
        cli_print_help();
        return EXIT_FAILURE;
    }

    if (cfg.show_help)
    {
        cli_print_help();
        return EXIT_SUCCESS;
    }

    array_init(&sensor_array, initial_capacity);

    array_push(&sensor_array, &records[0]);
    array_push(&sensor_array, &records[1]);
    array_push(&sensor_array, &records[2]);

    monthly_stats_t months[12] = {0};
    yearly_stats_t year = {0};

    ts_compute_stats(&sensor_array, months, &year);
    ts_print_month(&months[11]);
    ts_print_year(&year);

    array_free(&sensor_array);

    return EXIT_SUCCESS;
}
