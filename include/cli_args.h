#ifndef CLI_ARGS_H
#define CLI_ARGS_H

#include <stdbool.h>
#include <stdint.h>

// Сообщения
#define CLI_MSG_F_FLAG_IS_REQUIRED "The -f flag with the file name parameter is required!"
#define CLI_MSG_FILENAME_NOT_SPRECIFIED "The file name for the -f flag has not been specified!"
#define CLI_MSG_MONTH_NOT_SPRECIFIED "The month number for the -m flag is not specified!"
#define CLI_MSG_INVALID_FLAG "is not a valid flag!"
#define CLI_MSG_HELP                                                                               \
    "An application for annual temperature statistics.\n"                                          \
    "Use the following command-line parameters:\n"                                                 \
    "\t-h for help\n"                                                                              \
    "\t-v for verbose mode\n"                                                                      \
    "\t-f target filename\n"                                                                       \
    "\t-m [1-12] statistics for month\n"
#define CLI_MSG_INVALID_MONTH "is not a valid month number!"

/// @brief Структура для хранения текущей конфигурации программы
typedef struct
{
    const char *filename; /* значение -f; NULL если не задан */
    uint8_t month_filter; /* 0 = нет фильтра, 1..12 = конкретный месяц */
    bool verbose;
    bool show_help; /* -h */
} app_config_t;

/// @brief Парсинг аргументов командной строки, принимает argc, argv из main
/// @param argc Количество аргументов
/// @param argv Массив аргументов
/// @param cfg Структура - конфигурация программы
/// @return Результат, true - успех, false - ошибка
bool cli_parse(int argc, char *argv[], app_config_t *cfg);

/// @brief Вывод справки по CLI
/// @param
void cli_print_help(void);

#endif