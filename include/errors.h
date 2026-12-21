#ifndef ERRORS_H
#define ERRORS_H

#include <stddef.h>

// Если компилятор GCC или CLANG
#if defined(__GNUC__) || defined(__clang__)
// Макрос для условной компиляции проверки параметров VA функции как у printf
#define ERR_PRINTF_LIKE(fmt_idx, arg_idx) __attribute__((format(printf, fmt_idx, arg_idx)))
#else
// Пустая заглушка
#define ERR_PRINTF_LIKE(fmt_idx, arg_idx)
#endif

/// @brief Вывод в stderr сообщения об ошибке в строке файла
/// @param filename Имя файла с ошибкой, если NULL то <stdin>
/// @param line_number Номер строки с ошибкой
/// @param fmt Формат строки сообщения
/// @param ... Аргументы функции для подстановки в строку формата
void errors_report_file(const char *filename, size_t line_number, const char *fmt, ...)
    ERR_PRINTF_LIKE(3, 4);

/// @brief Вывод в stderr сообщения об ошибке в файле
/// @param filename Имя файла с ошибкой, если NULL то <stdin>
/// @param fmt Формат строки сообщения
/// @param ... Аргументы функции для подстановки в строку формата
void errors_report_file_line(const char *filename, const char *fmt, ...) ERR_PRINTF_LIKE(2, 3);

/// @brief Вывод в stderr сообщения об ошибке
/// @param fmt Формат строки сообщения
/// @param ... Аргументы функции для подстановки в строку формата
void errors_report(const char *fmt, ...) ERR_PRINTF_LIKE(1, 2);

#endif
