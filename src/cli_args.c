#include "cli_args.h"
#include "conversions.h"
#include "errors.h"
#include "validate_data.h"

#include <getopt.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// Сообщения
#define CLI_MSG_F_FLAG_IS_REQUIRED "The -f flag with the file name parameter is required!"
#define CLI_MSG_FILENAME_NOT_SPRECIFIED "The file name for the -f flag has not been specified!"
#define CLI_MSG_MONTH_NOT_SPRECIFIED "The month number for the -m flag is not specified!"
#define CLI_MSG_INVALID_FLAG "is not a valid flag!"
#define CLI_MSG_UNEXPECTED_ARG "is an unexpected argument!"
#define CLI_MSG_HELP                                                                               \
    "An application for annual temperature statistics.\n"                                          \
    "Use the following command-line parameters:\n"                                                 \
    "\t-h for help\n"                                                                              \
    "\t-v for verbose details about invalid data\n"                                                \
    "\t-f target filename\n"                                                                       \
    "\t-m [1-12] statistics for month\n"
#define CLI_MSG_INVALID_MONTH "is not a valid month number!"

bool cli_parse(int argc, char *argv[], app_config_t *cfg)
{
    if (cfg == NULL)
    {
        return false;
    }

    int opt = 0;
    bool is_opt_error = false;
    int invalid_opt = 0;

    bool is_show_help = false;
    bool is_verbose = false;
    char *filename = NULL;
    char *month_string = NULL;
    uint8_t month = 0;
    bool is_month_was_specified = false;

    optind = 1; // Сброс индекса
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
            // Показывать подробную информацию о невалидных данных (verbose)
            is_verbose = true;
            break;
        case 'f':
            // Задан флаг целевого файла
            filename = optarg; // optarg указывает на значение после -f
            break;
        case 'm':
            // Задан флаг целевого месяца
            is_month_was_specified = true;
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

    // Если была ошибка при разборе аргументов командной строки
    if (is_opt_error)
    {
        switch (invalid_opt)
        {
        case 'f':
            // Флаг -f передан, но без параметра
            errors_report_file_line(NULL, "ERROR: %s", CLI_MSG_FILENAME_NOT_SPRECIFIED);
            break;
        case 'm':
            // Флаг -m передан, но без параметра
            errors_report_file_line(NULL, "ERROR: %s", CLI_MSG_MONTH_NOT_SPRECIFIED);
            break;
        default:
            // Неизвестный флаг передан
            errors_report_file_line(NULL, "ERROR: \"-%c\" %s", (char)invalid_opt,
                                    CLI_MSG_INVALID_FLAG);
            break;
        }

        return false;
    }

    // Если после разбора аргументов командной строки остались нераспознанные аргументы
    // (позиционные)
    if (optind < argc)
    {
        errors_report("ERROR: %s: %s", argv[optind], CLI_MSG_UNEXPECTED_ARG);
        return false;
    }

    // Если флаг -f вообще не был передан
    if (!is_show_help && filename == NULL)
    {
        errors_report_file_line(NULL, "ERROR: %s", CLI_MSG_F_FLAG_IS_REQUIRED);
        return false;
    }

    // Если флаг месяца был передан с параметром, но его значение некорректное
    if (is_month_was_specified && (!conv_string_to(month_string, &month) || !validate_month(month)))
    {
        errors_report_file_line(NULL, "ERROR: \"%s\" %s\n", month_string, CLI_MSG_INVALID_MONTH);
        return false;
    }

    // Все ок, заполняем поля структуры конфигурации
    cfg->filename = filename;
    cfg->month_filter = month;
    cfg->show_help = is_show_help;
    cfg->verbose = is_verbose;

    return true;
}

void cli_print_help(void)
{
    (void)fputs(CLI_MSG_HELP, stdout);
}
