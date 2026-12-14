#ifndef CLI_ARGS_H
#define CLI_ARGS_H

#include <stdbool.h>
#include <stdint.h>

/// @brief Структура для хранения текущей конфигурации программы, полученная из агрументов
/// коммандной строки
typedef struct
{
    const char *filename; /* значение -f; NULL если не задан */
    uint8_t month_filter; /* 0 = нет фильтра, 1..12 = конкретный месяц */
    bool show_help;       /* -h */
} AppConfig_t;

/// @brief Парсинг аргументов командной строки
/// @param argc Количество аргументов
/// @param argv Массив аргументов
/// @param cfg Структура - конфигурация программы
/// @return Результат, true - успех, false - ошибка
bool cli_parse(int argc, char *argv[], AppConfig_t *cfg);

/// @brief Вывод справки по CLI
/// @param
void cli_print_help(void);

#endif