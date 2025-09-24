/**
 * @file uinput.c
 *
 * @brief User input management implementation
 */

/* System includes */
#include <stdbool.h>    /* bool, true, false */
#include <stdio.h>      /* FILE, fprintf */
#include <stdlib.h>     /* exit */
#include <time.h>       /* time_t, localtime */

/* Local includes */
#include <uinput.h>


/* Show usage */
void fprint_help(FILE *stream, const char *arg0)
{
    fprintf(stream, "Sunrise and sunset calculator\n");
    fprintf(stream, "Usage: %s <options>\n\n", arg0);
    fprintf(stream, "Options:\n");
    fprintf(stream,
        "  -d <date>    Date in format 'YYYY-mm-dd'\n");
    fprintf(stream,
        "  -x <lat>     Latitude (decimal)\n");
    fprintf(stream,
        "  -y <lon>     Longitude (decimal)\n");
    fprintf(stream,
        "  -o <offset>  Local offset\n");
    fprintf(stream,
        "  -s           Daylight savings information\n");
    fprintf(stream,
        "  -v           Verbose, show input values as well\n");
    fprintf(stream,
        "  -V           Show version and exit\n");
    fprintf(stream,
        "  -h           This help\n");
    fprintf(stream, "\n");
    fprintf(stream,
        "Examples: %s -d 2025-01-04 -x 42.878 -y -8.5444 -o 2 -s\n", arg0);
    fprintf(stream,
        "          %s -x 40.62862 -y -3.16185 -s -o 1\n\n", arg0);
    fprintf(stream, "If date is not provided, it defaults to the system.\n");
}


/* Show version to stream */
void fprint_version(FILE *stream, const char *arg0, const char *version)
{
    fprintf(stream, "%s -- %s\n", arg0, version);
}


/* Check if a date is valid */
bool is_valid_date(int year, int month, int day)
{
    if (year >= 1582 && year <= 9999) {
        /* Check month */
        if (month >= 1 && month <= 12) {
            /* check days */
            if ((day >= 1 && day <= 31) &&
                    (month == 1 || month == 3 ||
                     month == 5 || month == 7 ||
                     month == 8 || month == 10 || month == 12)) {
                return true;
            } else if ((day >= 1 && day <= 30) &&
                    (month == 4 || month == 6 ||
                     month == 9 || month == 11)) {
                return true;
            } else if ((day >= 1 && day <= 28) && (month == 2)) {
                return true;
            } else if (day == 29 && month == 2 &&
                    (year % 400 == 0 ||
                    (year % 4 == 0 && year % 100 != 0))) {
                return true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    }

    return false;
}


/* Get the system date */
void get_system_date(int *year, int *month, int *day)
{
    struct tm *current;
    time_t timenow;
    time(&timenow);

    current = localtime(&timenow);
    *month = current->tm_mon + 1;
    *day = current->tm_mday;
    *year = current->tm_year + 1900;
}


/* Exit with a reason and errorcode */
void exit_with_reason(FILE *stream, const int error_code,
        const char *prefix, const char *error_msg)
{
    if (prefix) {
        fprintf(stream, "%s: %s\n", prefix, error_msg);
    } else {
        fprintf(stream, "%s\n", error_msg);
    }

    exit(error_code);
}
