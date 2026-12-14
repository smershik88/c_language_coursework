#include "cli_args.h"
#include <stdbool.h>
#include <stdio.h>

bool cli_parse(int argc, char *argv[], AppConfig_t *cfg)
{
    return true;
}

void cli_print_help(void)
{
    (void)fputs("An application for annual temperature statistics.\n"
                "Use the following command-line parameters:\n"
                "\t-h for help\n"
                "\t-f target filename\n"
                "\t-m [1-12] statistics for month\n",
                stdout);
}