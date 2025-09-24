Sunrise and sunset algorithm
============================

Calculate sunrise and sunset time given coordinates (longitude and
latitude), and date.  If date is not provided, current date is used.

This algorithm was founded in 'Almanac for Computers', 1990, published
by the Nautical Almanac Office, United States Naval Observatory,
Washington DC, 20392.  As for today, this algorithm can be retrieved
online at <https://edwilliams.org/sunrise_sunset_algorithm.htm>.

## Usage

    suntime -- Version: 1.0.1 (2025-01-03)
    Sunrise and sunset calculator
    Usage: suntime <options>
     
    Options:
      -d <date>    Date in format 'YYYY-mm-dd'
      -x <lat>     Latitude (decimal)
      -y <lon>     Longitude (decimal)
      -o <offset>  Local offset
      -s           Daylight savings information
      -v           Verbose, show input values as well
      -V           Show version and exit
      -h           This help
     
    Examples: suntime -d 2025-01-04 -x 42.878 -y -8.5444 -o 2 -s
              suntime -x 40.62862 -y -3.16185 -s -o 1

## License

  - ISC License
  - Copyright (c) 2025, J. A. Corbal
  - Read [`COPYING`](COPYING) for more details
