#include "cli_args.h"
#include "csv_reader.h"
#include "errors.h"
#include "sensor_data.h"
#include "temp_stats.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MONTHS_NUMBER 12U

// Сообщения
#define MSG_ERR_DATA_CREATE "Failed to create a data array!"
#define MSG_ERR_CSV_READ "Reading the CSV file caused an error, the program will be terminated!"

int main(int argc, char *argv[])
{
    app_config_t cfg = {.filename = NULL, .month_filter = 0, .show_help = false, .verbose = false};
    csv_parse_stats_t csv_stats = {0};
    sensor_data_t *sensor_data = NULL;
    const size_t data_initial_capacity = 64U;

    // Если парсинг аргументов командной строки завершился с ошибкой - вывод справки и завершение
    // работы программы с ошибкой
    if (!cli_parse(argc, argv, &cfg))
    {
        cli_print_help();
        return EXIT_FAILURE;
    }

    // Если найден флаг -h в аргументах командной строки - вывод справки и нормальное завершение
    // работы программы
    if (cfg.show_help)
    {
        cli_print_help();
        return EXIT_SUCCESS;
    }

    // Создание динамического массива для данных
    sensor_data = sensor_data_create(data_initial_capacity);
    if (sensor_data == NULL)
    {
        errors_report("ERROR: %s", MSG_ERR_DATA_CREATE);
        return EXIT_FAILURE;
    }

    // Статистические данные
    monthly_stats_t months[MONTHS_NUMBER] = {0};
    yearly_stats_t year = {0};

    // Если чтение CSV-файла завершилось с ошибкой
    if (csv_read_file(cfg.filename, sensor_data, cfg.verbose, &csv_stats) != CSV_OK)
    {
        errors_report(MSG_ERR_CSV_READ);
        sensor_data_destroy(sensor_data);
        return EXIT_FAILURE;
    }

    // Вывод статистики разбора CSV-файла
    csv_print_parse_stats(&csv_stats);

    // Расчет статистики по месяцам и году
    ts_compute_stats(sensor_data, months, &year);

    // Если не установлен флаг фильтра по месяцу
    if (cfg.month_filter == 0)
    {
        ts_print_all_months(months, sizeof months / sizeof *months);
        ts_print_year(&year);
    }
    else
    {
        ts_print_one_month(&months[cfg.month_filter - 1U]);
    }

    sensor_data_destroy(sensor_data);
    return EXIT_SUCCESS;
}
