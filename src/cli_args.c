#include "cli_args.h"
#include "conversions.h"
#include "errors.h"
#include "validate_data.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

bool cli_parse(int argc, char *argv[], app_config_t *cfg)
{
    int opt = 0;
    bool is_opt_error = false;
    int invalid_opt = 0;

    bool is_show_help = false;
    bool is_verbose = false;
    char *filename = NULL;
    char *month_string = "default";
    uint8_t month = 0;

    opterr = 0; // Отключение вывода ошибок getopt в stderr

    // Строка "hvf:m:" означает:
    // 'h' — простой флаг без аргумента
    // 'v' — простой флаг без аргумента
    // 'f:' — флаг с обязательным аргументом (одно двоеточие)
    // 'm:' — флаг с обязательным аргументом (одно двоеточие)
    while ((opt = getopt(argc, argv, "hvf:m:")) != -1)
    {
        switch (opt)
        {
        case 'h':
            // Показать помощь
            is_show_help = true;
            break;
        case 'v':
            // Включен режим "verbose"
            is_verbose = true;
            break;
        case 'f':
            // Задан флаг целевого файла
            filename = optarg; // optarg указывает на значение после -f
            break;
        case 'm':
            // Задан флаг целевого месяца
            month_string = optarg; // optarg указывает на значение после -m
            break;
        case '?':
            // Срабатывает при неизвестном флаге или отсутствии обязательного аргумента
            invalid_opt = optopt;
            is_opt_error = true;
            break;
        default:
            break;
        }

        // Если получили неизвестный флаг или нет обязательного параметра у переданного флага, то
        // дальше параметры не разбираем, выводим ошибку
        if (is_opt_error)
        {
            break;
        }
    }

    if (is_opt_error)
    {
        switch (invalid_opt)
        {
        case 'f':
            // Флаг -f передан, но без параметра
            errors_report_file(NULL, "ERROR: %s", CLI_MSG_FILENAME_NOT_SPRECIFIED);
            break;
        case 'm':
            // Флаг -m передан, но без параметра
            errors_report_file(NULL, "ERROR: %s", CLI_MSG_MONTH_NOT_SPRECIFIED);
            break;
        default:
            // Неизвестный флаг передан
            errors_report_file(NULL, "ERROR: \"-%c\" %s", (char)invalid_opt, CLI_MSG_INVALID_FLAG);
            break;
        }

        return false;
    }

    // Если флаг -f вообще не был передан
    if (filename == NULL)
    {
        errors_report_file(NULL, "ERROR: %s", CLI_MSG_F_FLAG_IS_REQUIRED);
        return false;
    }

    // Если флаг месяца был передан с параметром, но его значение некорректное
    if (month_string != "default" &&
        (!conv_string_to(month_string, &month) || !validate_month(month)))
    {
        errors_report_file(NULL, "ERROR: \"%s\" %s\n", month_string, CLI_MSG_INVALID_MONTH);
        return false;
    }

    // Все ок, заполняем поля структуры конфигурации
    cfg->filename = filename;
    cfg->month_filter = month;
    cfg->verbose = is_verbose;
    cfg->show_help = is_show_help;

    return true;
}

void cli_print_help(void)
{
    (void)fputs(CLI_MSG_HELP, stdout);
}