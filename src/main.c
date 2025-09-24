/**
 * @file main.c
 *
 * @brief Sunrise and sunset algorithm
 *
 * This algorithm was founded in 'Almanac for Computers', 1990,
 * published by the Nautical Almanac Office, United States Naval
 * Observatory, Washington DC, 20392.
 * As for today, this algorithm can be retrieved online at
 * <https://edwilliams.org/sunrise_sunset_algorithm.htm>.
 *
 * @author J. A. Corbal <jcorbal@gmail.com>
 * @date Creation date: Fri Jan 3 22:12:21 UTC 2025
 * @date Last update: Fri Jan 3 22:12:21 UTC 2025
 *
 * @remark Didn't want to use @c typedef nor dynamic memory allocation
 *         (@a malloc, @a realloc and @a free) in this program
 *
 * @note Conforming to POSIX.1‑2001 (SUS v3)
 */

#define _POSIX_C_SOURCE 200112L /* POSIX.1-2001 */


/* System includes */
#include <stdbool.h>    /* bool, true, false */
#include <stdio.h>      /* stdout, stderr, [f]printf */
#include <stdlib.h>     /* strtod. strtol, NULL */
#include <unistd.h>     /* getopt */

/* Project includes */
#include <suntime.h>

/* Local includes */
#include <uinput.h>


#define P_BASENAME "suntime"
#define P_VERSION "Version: 1.0.1 (2025-01-03)"


/* Main entry */
int main(int argc, char *argv[])
{
    struct suntime_date_s date;                 /* Date structure */
    struct suntime_coords_s coords;             /* Long. & Lat. */
    int offset_local=0;                         /* Default local offset */
    enum suntime_ds_e ds = SUNTIME_DS_WINTER;   /* Default DST */
    char sunrise_str[10], sunset_str[10];       /* To store the output */
    bool verbose = false;                       /* Default verbosity level */
    struct suntime_s suntime;                   /* Main structure */
    int c;                                      /* User options */

    /* Default values for Madrid, Spain */
    coords.latitude = 40.416775;
    coords.longitude = -3.703790;

    /* Get user input */
    while ((c = getopt(argc, argv, "d:y:x:o:svh")) != -1) {
        char *p = NULL;
        switch (c) {
            case 'd':   /* Get the date in format 'YYYY-mm-dd' */
                date.year = (int) strtol(optarg, &p, 10);
                date.month = (int) strtol(++p, &p, 10);
                date.day = (int) strtol(++p, &p, 10);

                if (!is_valid_date(date.year, date.month, date.day)) {
                    exit_with_reason(stderr, 2, P_BASENAME,
                            "Invalid date\n");
                }
                break;

            case 'y':   /* Get the longitude */
                coords.longitude = strtod(optarg, NULL);
                break;

            case 'x':   /* Get the latitude */
                coords.latitude = strtod(optarg, NULL);
                break;

            case 'o':   /* Get the local offset */
                offset_local = (int) strtol(optarg, NULL, 10);
                break;

            case 's':   /* Set the daylight savings information */
                ds = SUNTIME_DS_SUMMER;
                break;

            case 'v':   /* Set verbose output */
                verbose = true;
                break;

            case 'h':   /* Show help and exit*/
                fprint_version(stdout, P_BASENAME, P_VERSION);
                fprint_help(stdout, P_BASENAME);
                return 0;   // exit(EXIT_SUCCESS);

            case '?':
            default:
                fprint_help(stderr, P_BASENAME);
                return 1;   // exit(EXIT_FAILURE);
        }
    } /* ! while(c) */

    /* Date not specified, get the system one */
    if (!is_valid_date(date.year, date.month, date.day)) {
        get_system_date(&(date.year), &date.month, &(date.day));
    }

    /* Missing coordinates */
    if (coords.latitude == 0.0 || coords.longitude == 0.0) {
        exit_with_reason(stderr, 2, P_BASENAME,
                "Missing mandatory coordinates\n");
    }

    /* Load the data */
    suntime_load_data(&suntime, date, coords, offset_local, ds);

    /* Generate the hour string and store it */
    suntime_sunrise2a(sunrise_str, suntime);
    suntime_sunset2a(sunset_str, suntime);

    /* Print the results */
    printf("Sunrise: %s\n", sunrise_str);
    printf("Sunset:  %s\n", sunset_str);

    /* Print verbose information */
    if (verbose) {
        puts("");
        printf("Date: %04d-%02d-%02d\n", date.year, date.month, date.day);
        printf("DST: %s\n", (ds) ? "true" : "false");
        printf("Offset: % d\n", offset_local);
        printf("Long.:% 12.6lf\n", coords.longitude);
        printf("Lat.: % 12.6lf\n", coords.latitude);
    }

    return 0;
}
