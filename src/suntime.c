/**
 * @file suntime.c
 *
 * @brief Sunrise and sunset calculations implementation
 */

/* System includes */
#include <math.h>   /* [a]sin, [a]cos, [a]tan, modf, fmod, floor, (?)M_PI */
#include <stdio.h>  /* snprintf */

/* Local includes */
#include <suntime.h>


#ifndef M_PI
#define M_PI (3.14159265358979323846)   /* pi = 4. * atan(1.) */
#endif /* ! M_PI */


/**
 * @brief Normalize any hour value to range [0, 24)
 *
 * @param[in] h Hour to be normalized
 *
 * @return Normalized hour in the range 0 <= @e h < 24
 */
static double s_norm24(double h)
{
    while (h < 0.) {
        h += 24.;
    }
    while (h >= 24.) {
        h -= 24.;
    }

    return h;
}


/**
 * @brief Calculate the day of the year @c (%j)
 *
 * @param[in] year  Year in format @e YYYY @c (%Y)
 * @param[in] month Month in format @e mm @c (%m)
 * @param[in] day   Day in format @e dd @c (%d) or @c (%e)
 *
 * @return Day of the year as integer
 */
static int s_day_of_year(int year, int month, int day)
{
    float n1 = floorf(275 * (float) month / 9.f);
    float n2 = floorf((float) (month + 9) / 12.f);
    float n3 = (1 + floorf(((float) year - 4.f *
                    floorf((float) year / 4.f) + 2) / 3.f));

    return (int) (n1 - (n2 * n3) + (float) day - 30);
}


/* Initialize the 'suntime_s' structure */
void suntime_load_data(struct suntime_s *suntime,
        struct suntime_date_s date, struct suntime_coords_s coords,
        int offset_local, enum suntime_ds_e ds)
{
    suntime->date = date;
    suntime->coords = coords;
    suntime->offset_local = offset_local;
    suntime->ds = ds;
}


/* Calculate local sunrise decimal hour */
double suntime_sunrise_dec(struct suntime_s *suntime)
{
    /* 1. First calculate the day of the year */
    double doy = s_day_of_year(
            suntime->date.year,
            suntime->date.month,
            suntime->date.day);

    /* 2. Convert the longitude to hour value and calculate an
     *    approximate time */
    double long_hour = suntime->coords.longitude / 15.;
    double t = doy + ((6 - long_hour) / 24.);   /* for rising time */

    /* 3. Calculate the Sun's mean anomaly */
    double mean_anomaly = (0.9856 * t) - 3.289;

    /* 4. Calculate the Sun's true longitude */
    double longitude_true = fmod(mean_anomaly + (1.916 * sin((M_PI/180) *
                    mean_anomaly)) + (0.020 * sin(2 * (M_PI / 180) *
                    mean_anomaly)) + 282.634, 360.0);

    /* 5a. Calculate the Sun's right ascension */
    double sun_right_asc = fmod(180 / M_PI * atan(0.91764 *
                tan((M_PI / 180) * longitude_true)), 360.0);

    /* 5b. Right ascension value needs to be in the same quadrant as
     *     longitude_true */   
    double l_quadrant  = floor(longitude_true / 90) * 90;
    double ra_quadrant = floor(sun_right_asc / 90) * 90;
    sun_right_asc = sun_right_asc + (l_quadrant - ra_quadrant);

    /* 5c. Right ascension value needs to be converted into hours */
    sun_right_asc = sun_right_asc / 15.;

    /* 6. Calculate the Sun's declination */
    double sin_dec = 0.39782 * sin((M_PI / 180) * longitude_true);
    double cos_dec = cos(asin(sin_dec));

    /* 7a. Calculate the Sun's local hour angle */
    double cos_hour = (sin((M_PI / 180) * SUNTIME_ZENITH) -
            (sin_dec * sin((M_PI / 180) * suntime->coords.latitude))) /
        (cos_dec * cos((M_PI / 180) * suntime->coords.latitude));
    /*   
    if (cos_hour >  1) 
        the sun never rises on this location (on the specified date)
    if (cos_hour < -1)
        the sun never sets on this location (on the specified date)
    */

    /* 7b. Finish calculating H and convert into hours */
    double H = 360 - (180 / M_PI) * acos(cos_hour); /* for rising time */
    H = H / 15.;

    /* 8. Calculate local mean time of rising/setting */
    double local_mean_time = H + sun_right_asc - (0.06571 * t) - 6.622;

    /* 9. Adjust back to UTC */
    double utc = s_norm24(local_mean_time - long_hour);

    /* 10. Convert UTC value to local time zone of latitude/longitude */
    return utc + suntime->offset_local + suntime->ds;
}


/* Calculate local sunset decimal hour */
double suntime_sunset_dec(struct suntime_s *suntime)
{
    /* 1. First calculate the day of the year */
    double doy = s_day_of_year(
            suntime->date.year,
            suntime->date.month,
            suntime->date.day);

    /* 2. Convert the longitude to hour value and calculate an
     *    approximate time */
    double long_hour = suntime->coords.longitude / 15.;
    double t = doy + ((18 - long_hour) / 24.);  /* for setting time */

    /* 3. Calculate the Sun's mean anomaly */
    double mean_anomaly = (0.9856 * t) - 3.289;

    /* 4. Calculate the Sun's true longitude */
    double longitude_true = fmod(mean_anomaly + (1.916 * sin((M_PI/180) *
                    mean_anomaly)) + (0.020 * sin(2 * (M_PI / 180) *
                    mean_anomaly)) + 282.634, 360.0);

    /* 5a. Calculate the Sun's right ascension */
    double sun_right_asc = fmod(180 / M_PI * atan(0.91764 *
                tan((M_PI / 180) * longitude_true)), 360.0);

    /* 5b. Right ascension value needs to be in the same quadrant as
     *     longitude_true */   
    double l_quadrant  = floor(longitude_true / 90) * 90;
    double ra_quadrant = floor(sun_right_asc / 90) * 90;
    sun_right_asc = sun_right_asc + (l_quadrant - ra_quadrant);

    /* 5c. Right ascension value needs to be converted into hours */
    sun_right_asc = sun_right_asc / 15.;

    /* 6. Calculate the Sun's declination */
    double sin_dec = 0.39782 * sin((M_PI / 180) * longitude_true);
    double cos_dec = cos(asin(sin_dec));

    /* 7a. Calculate the Sun's local hour angle */
    double cos_hour = (sin((M_PI / 180) * SUNTIME_ZENITH) -
            (sin_dec * sin((M_PI / 180) * suntime->coords.latitude))) /
        (cos_dec * cos((M_PI / 180) * suntime->coords.latitude));
    /*   
    if (cos_hour >  1) 
        the sun never rises on this location (on the specified date)
    if (cos_hour < -1)
        the sun never sets on this location (on the specified date)
    */

    /* 7b. Finish calculating H and convert into hours */
    double H = (180 / M_PI) * acos(cos_hour);       /* for setting time */
    H = H / 15.;

    /* 8. Calculate local mean time of rising/setting */
    double local_mean_time = H + sun_right_asc - (0.06571 * t) - 6.622;

    /* 9. Adjust back to UTC */
    double utc = s_norm24(local_mean_time - long_hour);

    /* 10. Convert UTC value to local time zone of latitude/longitude */
    return utc + suntime->offset_local + suntime->ds;
}


/* Calculate the decimal time using the function pointer */
double suntime_calc(struct suntime_s *suntime,
        double (*calc_f)(struct suntime_s *))
{
    return calc_f(suntime);
}


/* Convert decimal hour to ASCII */
void suntime_hd2a(char buf_str[], double hour_dec)
{
    double hours;
    double mins = modf(hour_dec, &hours) * 60.;
    double secs = modf(mins, &mins) * 60.;
    /* Also, milliseconds could be calculated, but it's not worth it */

    sprintf(buf_str, "%02d:%02d:%02d",
            (int) hours, (int) mins, (int) secs);
}
