#include "errors.h"
#include <stdarg.h>
#include <stdio.h>

void errors_report(const char *filename, size_t line_no, const char *fmt, ...)
{
    va_list ap;
    (void)fprintf(stderr, "%s:%zu: ", filename ? filename : "<stdin>", line_no);
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    (void)fputc('\n', stderr);
}

void errors_report_file(const char *filename, const char *fmt, ...)
{
    va_list ap;
    (void)fprintf(stderr, "%s: ", filename ? filename : "<stdin>");
    va_start(ap, fmt);
    (void)vfprintf(stderr, fmt, ap);
    va_end(ap);
    (void)fputc('\n', stderr);
}