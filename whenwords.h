#ifndef WHENWORDS_H
#define WHENWORDS_H

#include <time.h>
#include <stddef.h>

/**
 * whenwords - Human-friendly time formatting and parsing library
 * Version: 0.1.0
 *
 * All functions are pure - no side effects, no I/O, no system clock access.
 */

/**
 * Options for duration formatting
 */
typedef struct {
    int compact;      /* 0 = verbose ("2 hours, 30 minutes"), 1 = compact ("2h 30m") */
    int max_units;    /* Maximum number of units to display (default: 2) */
} duration_options_t;

/**
 * Default duration options: verbose format, max 2 units
 */
extern const duration_options_t DURATION_OPTIONS_DEFAULT;

/**
 * Returns a human-readable relative time string.
 *
 * @param timestamp The time to format (Unix seconds)
 * @param reference The reference time (Unix seconds)
 * @return String like "3 hours ago" or "in 2 days" (static buffer)
 *
 * Examples:
 *   timeago(now - 180, now) → "3 minutes ago"
 *   timeago(now + 7200, now) → "in 2 hours"
 */
const char* timeago(time_t timestamp, time_t reference);

/**
 * Formats a duration in seconds as a human-readable string.
 *
 * @param seconds Number of seconds (must be >= 0)
 * @param options Formatting options (NULL for defaults)
 * @return Formatted string like "2 hours, 30 minutes" (static buffer)
 *         Returns NULL on error (negative seconds)
 *
 * Examples:
 *   duration(3661, NULL) → "1 hour, 1 minute"
 *   duration(3661, &(duration_options_t){1, 2}) → "1h 1m"
 */
const char* duration(long seconds, const duration_options_t* options);

/**
 * Parses a human-written duration string into seconds.
 *
 * @param str Duration string like "2h 30m" or "2 hours 30 minutes"
 * @param result Pointer to store the parsed seconds
 * @return 0 on success, -1 on error
 *
 * Accepted formats:
 *   - Compact: "2h30m", "2h 30m"
 *   - Verbose: "2 hours 30 minutes"
 *   - Decimal: "2.5 hours"
 *   - Colon: "2:30" (h:mm), "1:30:00" (h:mm:ss)
 *
 * Examples:
 *   parse_duration("2h 30m", &result) → result = 9000
 *   parse_duration("90 minutes", &result) → result = 5400
 */
int parse_duration(const char* str, long* result);

/**
 * Returns a contextual date string.
 *
 * @param timestamp The date to format (Unix seconds)
 * @param reference The reference date (Unix seconds)
 * @return String like "Today", "Last Tuesday", or "March 5" (static buffer)
 *
 * Examples:
 *   human_date(today, today) → "Today"
 *   human_date(yesterday, today) → "Yesterday"
 *   human_date(last_week, today) → "Last Monday"
 */
const char* human_date(time_t timestamp, time_t reference);

/**
 * Formats a date range with smart abbreviation.
 *
 * @param start Start timestamp (Unix seconds)
 * @param end End timestamp (Unix seconds)
 * @return Formatted range like "March 5–7, 2024" (static buffer)
 *
 * Examples:
 *   date_range(mar5, mar7) → "March 5–7, 2024"
 *   date_range(mar5, apr7) → "March 5 – April 7, 2024"
 *   date_range(dec28_2024, jan3_2025) → "December 28, 2024 – January 3, 2025"
 */
const char* date_range(time_t start, time_t end);

#endif /* WHENWORDS_H */
