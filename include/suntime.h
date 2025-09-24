/**
 * @file suntime.h
 *
 * @brief Sunrise and sunset calculations declaration
 *
 * Example.  Get sunrise and sunset hours as ASCII strings & print them:
 * @code
 *  #include <stdio.h>
 *  #include <suntime.h>
 *
 *  int main(void)
 *  {
 *      char sunrise_str[10], sunset_str[10];
 *
 *      struct suntime_date_s date = { 2025, 1, 6 };
 *      struct suntime_coords_s coords = { 40.63, -3.16 };
 *      int offset_local = 1;
 *      enum suntime_ds_e ds = SUNTIME_DS_WINTER;
 *
 *      struct suntime_s suntime;
 *
 *      suntime_sunrise2a(sunrise_str, suntime);
 *      suntime_sunset2a(sunset_str, suntime);
 * 
 *      printf("Sunrise: %s\n", sunrise_str);
 *      printf("Sunset: %s\n", sunset_str);
 * 
 *      return 0;
 *  }
 * @endcode
 *
 * Example.  Get sunrise and sunset decimal hours for future operations:
 * @code
 *  #include <stdio.h>
 *  #include <suntime.h>
 *
 *  int main(void)
 *  {
 *      double sunrise_dec, sunset_dec;
 *
 *      struct suntime_date_s date = { 2025, 1, 6 };
 *      struct suntime_coords_s coords = { 40.63, -3.16 };
 *      int offset_local = 1;
 *      enum suntime_ds_e ds = SUNTIME_DS_WINTER;
 *
 *      struct suntime_s suntime;
 *
 *      sunrise_dec = suntime_calc(&suntime, suntime_sunrise_dec));
 *      sunset_dec = suntime_calc(&suntime, suntime_sunset_dec));
 * 
 *      printf("Sunrise (dec.): %lf\n", sunrise_dec);
 *      printf("Sunset (dec.): %lf\n", sunset_dec);
 * 
 *      return 0;
 *  }
 * @endcode
 */

#ifndef SUNTIME_H
#define SUNTIME_H

/**
 * @def SUNTIME_ZENITH
 *
 * @brief Sun's zenith for sunrise/sunset:
 *   - official     = 90 degrees 50 minutes ~= 90.833333 degrees
 *   - civil        = 96 degrees
 *   - nautical     = 102 degrees
 *   - astronomical = 108 degrees
 */
#define SUNTIME_ZENITH (-0.83333333333333333333)    /* (degrees) */


/**
 * @enum suntime_ds_e
 *
 * @brief Possible daylight savings seasons
 *
 * @note Commented type declaration to test C23 standard
 *       (see @c -Wenum-conversion and @c -Werror=enum-conversion)
 */
enum suntime_ds_e /*: short int*/ {
    SUNTIME_DS_WINTER=0,    /**< Winter daylight savings */
    SUNTIME_DS_SUMMER,      /**< Summer daylight savings */
};


/**
 * @struct suntime_coords_s
 *
 * @brief Latitude and longitude
 */
struct suntime_coords_s {
    double latitude;        /**< Latitude in decimal degrees */
    double longitude;       /**< Longitude in decimal degrees */
};


/**
 * @struct suntime_date_s
 *
 * @brief Date structure: year, month and day
 */
struct suntime_date_s {
    int year;   /**< Year in format @e YYYY @c (%Y) */
    int month;  /**< Month in format @e mm @c (%m) */
    int day;    /**< Day in format @e dd @c (%d) or @c (%e) */
};


/**
 * @struct suntime_s
 *
 * @brief Structure with information to calculate sunrise and sunset
 *
 * @note @e ds Daylight savings will be 1 (@e SUNTIME_DS_SUMMER) if it
 *             is effective during summer, otherwise it should be 0
 *             (@e SUNTIME_DS_WINTER)
 *
 * @note The members @e calc_f and @e time_str will be initialized as
 *       @c NULL and @c '\0' respectively and will only have a value
 *       after the function @e suntime_calc is invoked.  The calculation
 *       function could be @e suntime_sunrise or @e suntime_sunset, both
 *       giving the result in decimal hour.
 *
 * @see suntime_coords_s, suntime_date_s, suntime_ds_e
 * @see suntime_sunrise, suntime_sunset
 */
struct suntime_s {
    struct suntime_date_s date;     /**< Date: year, month and day */
    struct suntime_coords_s coords; /**< Longitude and latitude */
    int offset_local;               /**< Local offset depending on
                                         which hemisphere */
    enum suntime_ds_e ds;           /**< Daylight savings depending if
                                         it's summer or winter */
};


/* Prototypes */
/**
 * @brief Initialize a structure of type @e suntime_s
 *
 * @param[out] suntime      Where to store the structure data
 * @param[in]  date         Date: year, month and day
 * @param[in]  coords       Longitude and latitude
 * @param[in]  offset_local Hemisphere
 * @param[in]  ds           Daylight savings
 *
 * @see suntime_s
 */
void suntime_load_data(struct suntime_s *suntime,
        struct suntime_date_s date, struct suntime_coords_s coords,
        int offset_local, enum suntime_ds_e ds);

/**
 * @brief Calculate local sunrise decimal hour
 *
 * @param[in] suntime_info Pointer to the structure information
 *
 * @return Local sunrise time in decimal format
 *
 * @see suntime_s
 */
double suntime_sunrise_dec(struct suntime_s *suntime);

/**
 * @brief Calculate local sunset decimal hour
 *
 * @param[in] suntime_info Pointer to the structure information
 *
 * @return Local sunset time in decimal format
 *
 * @see suntime_s
 */
double suntime_sunset_dec(struct suntime_s *suntime);

/**
 * @brief Calculate the decimal time using the function pointer
 *
 * @param[out] suntime Structure to store the result in (by reference)
 * @param[in]  calc_f  Function pointer to the calculating function
 *
 * @return Hour decimal value for the event calculated by @e calc_f
 */
double suntime_calc(struct suntime_s *suntime,
        double (*calc_f)(struct suntime_s *));

/**
 * @brief Convert decimal hour to a formatted ASCII string @c (HH:MM)
 *
 * @param[out] buf_str  Local time as string (by reference)
 * @param[in]  hour_dec Local decimal hour*
 */
void suntime_hd2a(char buf_str[], double hour_dec);

/**
 * @brief Macro that evaluates to the sunrise calculation and store it
 *        in a ASCII string buffer in hour format @c (HH:MM)
 *
 * @see suntime_calc, suntime_sunrise_dec
 */
#define suntime_sunrise2a(buf, suntime) \
    suntime_hd2a(buf, suntime_calc(&(suntime), suntime_sunrise_dec))

/**
 * @brief Macro that evaluates to the sunset calculation and store it
 *        in a ASCII string buffer in hour format @c (HH:MM)
 *
 * @see suntime_calc, suntime_sunset_dec
 */
#define suntime_sunset2a(buf, suntime) \
    suntime_hd2a(buf, suntime_calc(&(suntime), suntime_sunset_dec))


#endif /* ! SUNTIME_H */
