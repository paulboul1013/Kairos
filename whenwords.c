#include "whenwords.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define BUFFER_SIZE 256

/* Static buffers for return values */
static char timeago_buffer[BUFFER_SIZE];
static char duration_buffer[BUFFER_SIZE];
static char human_date_buffer[BUFFER_SIZE];
static char date_range_buffer[BUFFER_SIZE];

/* Default duration options */
const duration_options_t DURATION_OPTIONS_DEFAULT = {
    .compact = 0,
    .max_units = 2
};

/* Time constants */
#define MINUTE 60
#define HOUR 3600
#define DAY 86400
#define MONTH 2592000  /* 30 days */
#define YEAR 31536000  /* 365 days */

/* Helper function to round half-up */
static long round_half_up(double value) {
    return (long)(value + 0.5);
}

/* timeago implementation */
const char* timeago(time_t timestamp, time_t reference) {
    long diff = (long)(reference - timestamp);
    int is_future = 0;

    if (diff < 0) {
        diff = -diff;
        is_future = 1;
    }

    /* Just now: 0-44 seconds */
    if (diff < 45) {
        snprintf(timeago_buffer, BUFFER_SIZE, "just now");
    }
    /* 1 minute: 45-89 seconds */
    else if (diff < 90) {
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in 1 minute" : "1 minute ago");
    }
    /* Minutes: 90 seconds - 44 minutes */
    else if (diff < 45 * MINUTE) {
        long minutes = round_half_up((double)diff / MINUTE);
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in %ld minutes" : "%ld minutes ago", minutes);
    }
    /* 1 hour: 45-89 minutes */
    else if (diff < 90 * MINUTE) {
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in 1 hour" : "1 hour ago");
    }
    /* Hours: 90 minutes - 21 hours */
    else if (diff < 22 * HOUR) {
        long hours = round_half_up((double)diff / HOUR);
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in %ld hours" : "%ld hours ago", hours);
    }
    /* 1 day: 22-35 hours */
    else if (diff < 36 * HOUR) {
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in 1 day" : "1 day ago");
    }
    /* Days: 36 hours - 25 days */
    else if (diff < 26 * DAY) {
        long days = round_half_up((double)diff / DAY);
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in %ld days" : "%ld days ago", days);
    }
    /* 1 month: 26-45 days */
    else if (diff < 46 * DAY) {
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in 1 month" : "1 month ago");
    }
    /* Months: 46 days - 319 days */
    else if (diff < 320 * DAY) {
        long months = round_half_up((double)diff / MONTH);
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in %ld months" : "%ld months ago", months);
    }
    /* 1 year: 320-547 days */
    else if (diff < 548 * DAY) {
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in 1 year" : "1 year ago");
    }
    /* Years: 548+ days */
    else {
        long years = round_half_up((double)diff / YEAR);
        snprintf(timeago_buffer, BUFFER_SIZE, is_future ? "in %ld years" : "%ld years ago", years);
    }

    return timeago_buffer;
}

/* duration implementation */
const char* duration(long seconds, const duration_options_t* options) {
    if (seconds < 0) {
        return NULL;  /* Error: negative seconds */
    }

    /* Use default options if NULL */
    duration_options_t opts = DURATION_OPTIONS_DEFAULT;
    if (options) {
        opts = *options;
    }

    /* Calculate units with rounding consideration */
    long units[6];  /* years, months, days, hours, minutes, seconds */
    long divisors[6] = {YEAR, MONTH, DAY, HOUR, MINUTE, 1};

    /* First pass: calculate all units */
    long remaining = seconds;
    for (int i = 0; i < 6; i++) {
        units[i] = remaining / divisors[i];
        remaining = remaining % divisors[i];
    }

    /* Apply rounding when max_units is reached */
    /* Find which units have non-zero values */
    int non_zero_count = 0;
    int last_unit_index = -1;
    for (int i = 0; i < 6; i++) {
        if (units[i] > 0) {
            non_zero_count++;
            last_unit_index = i;
        }
    }

    /* If we have more non-zero units than max_units, we need to round */
    if (non_zero_count > opts.max_units) {
        /* Find the index of the last unit we'll display */
        int display_count = 0;
        int last_displayed = -1;
        for (int i = 0; i < 6; i++) {
            if (units[i] > 0) {
                display_count++;
                if (display_count == opts.max_units) {
                    last_displayed = i;
                    break;
                }
            }
        }

        /* Calculate remaining time after last displayed unit */
        if (last_displayed >= 0 && last_displayed < 5) {
            long remainder = 0;
            for (int i = last_displayed + 1; i < 6; i++) {
                remainder += units[i] * divisors[i];
            }

            /* Round up if remainder >= half of the last displayed unit */
            if (remainder >= divisors[last_displayed] / 2) {
                units[last_displayed]++;

                /* Handle carry-over */
                for (int i = last_displayed; i > 0; i--) {
                    if (units[i] >= divisors[i-1] / divisors[i]) {
                        units[i-1]++;
                        units[i] = 0;
                    }
                }
            }

            /* Clear units after last displayed */
            for (int i = last_displayed + 1; i < 6; i++) {
                units[i] = 0;
            }
        }
    }

    /* Build output string */
    char* buf = duration_buffer;
    int buf_len = BUFFER_SIZE;
    int pos = 0;
    int units_shown = 0;

    const char* singular_names[] = {"year", "month", "day", "hour", "minute", "second"};
    const char* plural_names[] = {"years", "months", "days", "hours", "minutes", "seconds"};
    const char* compact_names[] = {"y", "mo", "d", "h", "m", "s"};

    for (int i = 0; i < 6 && units_shown < opts.max_units; i++) {
        if (units[i] > 0) {
            if (units_shown > 0) {
                if (opts.compact) {
                    pos += snprintf(buf + pos, buf_len - pos, " ");
                } else {
                    pos += snprintf(buf + pos, buf_len - pos, ", ");
                }
            }

            if (opts.compact) {
                pos += snprintf(buf + pos, buf_len - pos, "%ld%s", units[i], compact_names[i]);
            } else {
                pos += snprintf(buf + pos, buf_len - pos, "%ld %s", units[i],
                               units[i] == 1 ? singular_names[i] : plural_names[i]);
            }
            units_shown++;
        }
    }

    /* Handle zero duration */
    if (units_shown == 0) {
        if (opts.compact) {
            snprintf(buf, buf_len, "0s");
        } else {
            snprintf(buf, buf_len, "0 seconds");
        }
    }

    return duration_buffer;
}

/* Helper function for parse_duration */
static int is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ',';
}

static void skip_whitespace(const char** str) {
    while (is_whitespace(**str)) {
        (*str)++;
    }
}

/* parse_duration implementation */
int parse_duration(const char* str, long* result) {
    if (!str || !result) {
        return -1;
    }

    /* Check for empty string */
    const char* p = str;
    skip_whitespace(&p);
    if (*p == '\0') {
        return -1;  /* Error: empty string */
    }

    /* Try colon notation first (h:mm or h:mm:ss) */
    int has_colon = 0;
    for (const char* c = str; *c; c++) {
        if (*c == ':') {
            has_colon = 1;
            break;
        }
    }

    if (has_colon) {
        int hours = 0, minutes = 0, seconds = 0;
        int count = sscanf(str, "%d:%d:%d", &hours, &minutes, &seconds);
        if (count < 2) {
            return -1;
        }
        if (hours < 0 || minutes < 0 || seconds < 0) {
            return -1;
        }
        *result = hours * HOUR + minutes * MINUTE + seconds;
        return 0;
    }

    /* Parse unit-based format */
    long total = 0;
    int found_any = 0;

    p = str;
    while (*p) {
        skip_whitespace(&p);
        if (*p == '\0') break;

        /* Check for "and" */
        if (strncasecmp(p, "and", 3) == 0 && (is_whitespace(p[3]) || p[3] == '\0')) {
            p += 3;
            skip_whitespace(&p);
            continue;
        }

        /* Parse number (can be decimal) */
        char* endptr;
        double value = strtod(p, &endptr);

        if (endptr == p) {
            /* No number found */
            if (!found_any) {
                return -1;  /* Error: no parseable units */
            }
            break;
        }

        if (value < 0) {
            return -1;  /* Error: negative value */
        }

        p = endptr;
        skip_whitespace(&p);

        /* Parse unit */
        const char* unit_start = p;
        while (*p && !is_whitespace(*p) && isalpha(*p)) {
            p++;
        }

        size_t unit_len = p - unit_start;
        if (unit_len == 0) {
            return -1;  /* Error: no unit found */
        }

        /* Match unit */
        char unit[32];
        if (unit_len >= sizeof(unit)) unit_len = sizeof(unit) - 1;
        for (size_t i = 0; i < unit_len; i++) {
            unit[i] = tolower(unit_start[i]);
        }
        unit[unit_len] = '\0';

        long multiplier = 0;

        /* Seconds */
        if (strcmp(unit, "s") == 0 || strcmp(unit, "sec") == 0 ||
            strcmp(unit, "secs") == 0 || strcmp(unit, "second") == 0 ||
            strcmp(unit, "seconds") == 0) {
            multiplier = 1;
        }
        /* Minutes */
        else if (strcmp(unit, "m") == 0 || strcmp(unit, "min") == 0 ||
                 strcmp(unit, "mins") == 0 || strcmp(unit, "minute") == 0 ||
                 strcmp(unit, "minutes") == 0) {
            multiplier = MINUTE;
        }
        /* Hours */
        else if (strcmp(unit, "h") == 0 || strcmp(unit, "hr") == 0 ||
                 strcmp(unit, "hrs") == 0 || strcmp(unit, "hour") == 0 ||
                 strcmp(unit, "hours") == 0) {
            multiplier = HOUR;
        }
        /* Days */
        else if (strcmp(unit, "d") == 0 || strcmp(unit, "day") == 0 ||
                 strcmp(unit, "days") == 0) {
            multiplier = DAY;
        }
        /* Weeks */
        else if (strcmp(unit, "w") == 0 || strcmp(unit, "wk") == 0 ||
                 strcmp(unit, "wks") == 0 || strcmp(unit, "week") == 0 ||
                 strcmp(unit, "weeks") == 0) {
            multiplier = 7 * DAY;
        }
        else {
            return -1;  /* Error: unknown unit */
        }

        total += (long)(value * multiplier);
        found_any = 1;
    }

    if (!found_any) {
        return -1;  /* Error: no parseable units */
    }

    *result = total;
    return 0;
}

/* human_date implementation */
const char* human_date(time_t timestamp, time_t reference) {
    struct tm tm_timestamp, tm_reference;
    gmtime_r(&timestamp, &tm_timestamp);
    gmtime_r(&reference, &tm_reference);

    /* Calculate day difference */
    long diff = (long)(timestamp - reference);
    long day_diff = diff / DAY;

    /* Check if same day */
    if (tm_timestamp.tm_year == tm_reference.tm_year &&
        tm_timestamp.tm_yday == tm_reference.tm_yday) {
        snprintf(human_date_buffer, BUFFER_SIZE, "Today");
        return human_date_buffer;
    }

    /* Check if yesterday */
    if (day_diff == -1 || (day_diff == 0 && tm_timestamp.tm_yday == tm_reference.tm_yday - 1)) {
        /* More precise check */
        time_t yesterday = reference - DAY;
        struct tm tm_yesterday;
        gmtime_r(&yesterday, &tm_yesterday);
        if (tm_timestamp.tm_year == tm_yesterday.tm_year &&
            tm_timestamp.tm_yday == tm_yesterday.tm_yday) {
            snprintf(human_date_buffer, BUFFER_SIZE, "Yesterday");
            return human_date_buffer;
        }
    }

    /* Check if tomorrow */
    if (day_diff == 1 || (day_diff == 0 && tm_timestamp.tm_yday == tm_reference.tm_yday + 1)) {
        time_t tomorrow = reference + DAY;
        struct tm tm_tomorrow;
        gmtime_r(&tomorrow, &tm_tomorrow);
        if (tm_timestamp.tm_year == tm_tomorrow.tm_year &&
            tm_timestamp.tm_yday == tm_tomorrow.tm_yday) {
            snprintf(human_date_buffer, BUFFER_SIZE, "Tomorrow");
            return human_date_buffer;
        }
    }

    /* Check if within past 7 days (Last Weekday) */
    if (diff < 0 && diff >= -7 * DAY) {
        /* Count actual days */
        int days_back = 0;
        time_t check_time = reference;
        struct tm tm_check;

        for (days_back = 1; days_back <= 7; days_back++) {
            check_time = reference - (days_back * DAY);
            gmtime_r(&check_time, &tm_check);
            if (tm_check.tm_year == tm_timestamp.tm_year &&
                tm_check.tm_yday == tm_timestamp.tm_yday) {
                break;
            }
        }

        if (days_back >= 2 && days_back <= 6) {
            const char* weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                                     "Thursday", "Friday", "Saturday"};
            snprintf(human_date_buffer, BUFFER_SIZE, "Last %s", weekdays[tm_timestamp.tm_wday]);
            return human_date_buffer;
        }
    }

    /* Check if within next 7 days (This Weekday) */
    if (diff > 0 && diff <= 7 * DAY) {
        int days_forward = 0;
        time_t check_time = reference;
        struct tm tm_check;

        for (days_forward = 1; days_forward <= 7; days_forward++) {
            check_time = reference + (days_forward * DAY);
            gmtime_r(&check_time, &tm_check);
            if (tm_check.tm_year == tm_timestamp.tm_year &&
                tm_check.tm_yday == tm_timestamp.tm_yday) {
                break;
            }
        }

        if (days_forward >= 2 && days_forward <= 6) {
            const char* weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                                     "Thursday", "Friday", "Saturday"};
            snprintf(human_date_buffer, BUFFER_SIZE, "This %s", weekdays[tm_timestamp.tm_wday]);
            return human_date_buffer;
        }
    }

    /* Same year: Month Day */
    if (tm_timestamp.tm_year == tm_reference.tm_year) {
        const char* months[] = {"January", "February", "March", "April", "May", "June",
                               "July", "August", "September", "October", "November", "December"};
        snprintf(human_date_buffer, BUFFER_SIZE, "%s %d",
                months[tm_timestamp.tm_mon], tm_timestamp.tm_mday);
        return human_date_buffer;
    }

    /* Different year: Month Day, Year */
    const char* months[] = {"January", "February", "March", "April", "May", "June",
                           "July", "August", "September", "October", "November", "December"};
    snprintf(human_date_buffer, BUFFER_SIZE, "%s %d, %d",
            months[tm_timestamp.tm_mon], tm_timestamp.tm_mday, tm_timestamp.tm_year + 1900);

    return human_date_buffer;
}

/* date_range implementation */
const char* date_range(time_t start, time_t end) {
    /* Swap if start > end */
    if (start > end) {
        time_t temp = start;
        start = end;
        end = temp;
    }

    struct tm tm_start, tm_end;
    gmtime_r(&start, &tm_start);
    gmtime_r(&end, &tm_end);

    const char* months[] = {"January", "February", "March", "April", "May", "June",
                           "July", "August", "September", "October", "November", "December"};

    /* Same day */
    if (tm_start.tm_year == tm_end.tm_year &&
        tm_start.tm_yday == tm_end.tm_yday) {
        snprintf(date_range_buffer, BUFFER_SIZE, "%s %d, %d",
                months[tm_start.tm_mon], tm_start.tm_mday, tm_start.tm_year + 1900);
        return date_range_buffer;
    }

    /* Same month and year */
    if (tm_start.tm_year == tm_end.tm_year &&
        tm_start.tm_mon == tm_end.tm_mon) {
        snprintf(date_range_buffer, BUFFER_SIZE, "%s %d–%d, %d",
                months[tm_start.tm_mon], tm_start.tm_mday, tm_end.tm_mday,
                tm_start.tm_year + 1900);
        return date_range_buffer;
    }

    /* Same year, different months */
    if (tm_start.tm_year == tm_end.tm_year) {
        snprintf(date_range_buffer, BUFFER_SIZE, "%s %d – %s %d, %d",
                months[tm_start.tm_mon], tm_start.tm_mday,
                months[tm_end.tm_mon], tm_end.tm_mday,
                tm_start.tm_year + 1900);
        return date_range_buffer;
    }

    /* Different years */
    snprintf(date_range_buffer, BUFFER_SIZE, "%s %d, %d – %s %d, %d",
            months[tm_start.tm_mon], tm_start.tm_mday, tm_start.tm_year + 1900,
            months[tm_end.tm_mon], tm_end.tm_mday, tm_end.tm_year + 1900);

    return date_range_buffer;
}
