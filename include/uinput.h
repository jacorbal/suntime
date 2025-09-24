/**
 * @file uinput.h
 *
 * @brief User input management declaration
 */

#ifndef UINPUT_H
#define UINPUT_H

#include <stdbool.h>    /* bool */


/**
 * @brief Show usage
 *
 * @param[out] stream Stream where to write this information
 * @param[in]  arg0   Name of this program
 */
void fprint_help(FILE *stream, const char *arg0);

/**
 * @brief Show version to stream
 *
 * @param[out] stream  Stream where to write this information
 * @param[in]  arg0    Name of this program to print
 * @param[in]  version The version to print
 */
void fprint_version(FILE *stream, const char *arg0, const char *version);

/**
 * @brief Test if a date is valid
 *
 * @param[in] year  Year
 * @param[in] month Month
 * @param[in] day   Day
 *
 * @return @c true if valid, or otherwise
 *
 * @note Minimun value for @e year is 1582 because of the primitiveness
 *       use to calculate a leap year.
 */
bool is_valid_date(int year, int month, int day);

/**
 * @brief Get the system date
 *
 * @param[out] year  Year
 * @param[out] month Month
 * @param[out] day   Day
 */
void get_system_date(int *year, int *month, int *day);

/**
 * @brief Exit with error code and displays a message
 *
 * @param[out] stream     Stream where to output the message
 * @param[in]  error_code Exit status
 * @param[in]  prefix     Prefix before error message, if any
 * @param[in]  error_msg  Error message
 */
void exit_with_reason(FILE *stream, const int error_code,
        const char *prefix, const char *error_msg);


#endif /* ! UINPUT_H */
