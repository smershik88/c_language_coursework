#include "errors.h"

#include <stdarg.h>
#include <stdio.h>

void errors_report_file(const char *filename, size_t line_number, const char *fmt, ...)
{
    va_list ap;
    (void)fprintf(stderr, "%s:%zu: ", filename ? filename : "<stdin>", line_number);
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    (void)fputc('\n', stderr);
}

void errors_report_file_line(const char *filename, const char *fmt, ...)
{
    va_list ap;
    (void)fprintf(stderr, "%s: ", filename ? filename : "<stdin>");
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    (void)fputc('\n', stderr);
}

void errors_report(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    (void)fputc('\n', stderr);
}
