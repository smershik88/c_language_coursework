#include "cli_args.h"
#include "errors.h"
#include "sensor_data.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    const size_t initial_capacity = 32U;
    SensorArray_t sensor_array;

    SensorRecord_t records[] = {
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10},
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10},
        {.year = 2026, .month = 12, .day = 20, .hour = 16, .minute = 10, .temperature = -10}};

    cli_print_help();

    array_init(&sensor_array, initial_capacity);

    array_push(&sensor_array, &records[0]);
    array_push(&sensor_array, &records[1]);
    array_push(&sensor_array, &records[2]);

    printf("temp = %d\n", sensor_array.data[1].temperature);

    array_free(&sensor_array);

    return EXIT_SUCCESS;
}
