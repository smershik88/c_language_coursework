#include "cli_args.h"
#include "errors.h"
#include "sensor_data.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    AppConfig_t cfg = {.filename = NULL, .month_filter = 0, .verbose = false, .show_help = false};

    const size_t initial_capacity = 32U;
    SensorArray_t sensor_array;

    SensorRecord_t records[] = {
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10},
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10},
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10}};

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

    printf("temp = %d\n", sensor_array.data[1].temperature);

    array_free(&sensor_array);

    return EXIT_SUCCESS;
}
