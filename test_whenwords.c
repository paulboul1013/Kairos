#include "whenwords.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int tests_passed = 0;
int tests_failed = 0;

#define ASSERT_STR_EQ(actual, expected, test_name) \
    do { \
        if (actual == NULL) { \
            printf("FAIL: %s - got NULL, expected \"%s\"\n", test_name, expected); \
            tests_failed++; \
        } else if (strcmp(actual, expected) != 0) { \
            printf("FAIL: %s - got \"%s\", expected \"%s\"\n", test_name, actual, expected); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", test_name); \
            tests_passed++; \
        } \
    } while(0)

#define ASSERT_LONG_EQ(actual, expected, test_name) \
    do { \
        if (actual != expected) { \
            printf("FAIL: %s - got %ld, expected %ld\n", test_name, actual, expected); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", test_name); \
            tests_passed++; \
        } \
    } while(0)

#define ASSERT_NULL(actual, test_name) \
    do { \
        if (actual != NULL) { \
            printf("FAIL: %s - expected NULL, got \"%s\"\n", test_name, actual); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", test_name); \
            tests_passed++; \
        } \
    } while(0)

#define ASSERT_ERROR(result, test_name) \
    do { \
        if (result == 0) { \
            printf("FAIL: %s - expected error (non-zero), got success (0)\n", test_name); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", test_name); \
            tests_passed++; \
        } \
    } while(0)

/* ========================================================================
 * TIMEAGO TESTS (37 tests)
 * ======================================================================== */

void test_timeago_just_now_identical(void) {
    const char* result = timeago(1704067200, 1704067200);
    ASSERT_STR_EQ(result, "just now", "just now - identical timestamps");
}

void test_timeago_just_now_30_seconds(void) {
    const char* result = timeago(1704067170, 1704067200);
    ASSERT_STR_EQ(result, "just now", "just now - 30 seconds ago");
}

void test_timeago_just_now_44_seconds(void) {
    const char* result = timeago(1704067156, 1704067200);
    ASSERT_STR_EQ(result, "just now", "just now - 44 seconds ago");
}

void test_timeago_1_minute_45_seconds(void) {
    const char* result = timeago(1704067155, 1704067200);
    ASSERT_STR_EQ(result, "1 minute ago", "1 minute ago - 45 seconds");
}

void test_timeago_1_minute_89_seconds(void) {
    const char* result = timeago(1704067111, 1704067200);
    ASSERT_STR_EQ(result, "1 minute ago", "1 minute ago - 89 seconds");
}

void test_timeago_2_minutes_90_seconds(void) {
    const char* result = timeago(1704067110, 1704067200);
    ASSERT_STR_EQ(result, "2 minutes ago", "2 minutes ago - 90 seconds");
}

void test_timeago_30_minutes(void) {
    const char* result = timeago(1704065400, 1704067200);
    ASSERT_STR_EQ(result, "30 minutes ago", "30 minutes ago");
}

void test_timeago_44_minutes(void) {
    const char* result = timeago(1704064560, 1704067200);
    ASSERT_STR_EQ(result, "44 minutes ago", "44 minutes ago");
}

void test_timeago_1_hour_45_minutes(void) {
    const char* result = timeago(1704064500, 1704067200);
    ASSERT_STR_EQ(result, "1 hour ago", "1 hour ago - 45 minutes");
}

void test_timeago_1_hour_89_minutes(void) {
    const char* result = timeago(1704061860, 1704067200);
    ASSERT_STR_EQ(result, "1 hour ago", "1 hour ago - 89 minutes");
}

void test_timeago_2_hours_90_minutes(void) {
    const char* result = timeago(1704061800, 1704067200);
    ASSERT_STR_EQ(result, "2 hours ago", "2 hours ago - 90 minutes");
}

void test_timeago_5_hours(void) {
    const char* result = timeago(1704049200, 1704067200);
    ASSERT_STR_EQ(result, "5 hours ago", "5 hours ago");
}

void test_timeago_21_hours(void) {
    const char* result = timeago(1703991600, 1704067200);
    ASSERT_STR_EQ(result, "21 hours ago", "21 hours ago");
}

void test_timeago_1_day_22_hours(void) {
    const char* result = timeago(1703988000, 1704067200);
    ASSERT_STR_EQ(result, "1 day ago", "1 day ago - 22 hours");
}

void test_timeago_1_day_35_hours(void) {
    const char* result = timeago(1703941200, 1704067200);
    ASSERT_STR_EQ(result, "1 day ago", "1 day ago - 35 hours");
}

void test_timeago_2_days_36_hours(void) {
    const char* result = timeago(1703937600, 1704067200);
    ASSERT_STR_EQ(result, "2 days ago", "2 days ago - 36 hours");
}

void test_timeago_7_days(void) {
    const char* result = timeago(1703462400, 1704067200);
    ASSERT_STR_EQ(result, "7 days ago", "7 days ago");
}

void test_timeago_25_days(void) {
    const char* result = timeago(1701907200, 1704067200);
    ASSERT_STR_EQ(result, "25 days ago", "25 days ago");
}

void test_timeago_1_month_26_days(void) {
    const char* result = timeago(1701820800, 1704067200);
    ASSERT_STR_EQ(result, "1 month ago", "1 month ago - 26 days");
}

void test_timeago_1_month_45_days(void) {
    const char* result = timeago(1700179200, 1704067200);
    ASSERT_STR_EQ(result, "1 month ago", "1 month ago - 45 days");
}

void test_timeago_2_months_46_days(void) {
    const char* result = timeago(1700092800, 1704067200);
    ASSERT_STR_EQ(result, "2 months ago", "2 months ago - 46 days");
}

void test_timeago_6_months(void) {
    const char* result = timeago(1688169600, 1704067200);
    ASSERT_STR_EQ(result, "6 months ago", "6 months ago");
}

void test_timeago_11_months_319_days(void) {
    const char* result = timeago(1676505600, 1704067200);
    ASSERT_STR_EQ(result, "11 months ago", "11 months ago - 319 days");
}

void test_timeago_1_year_320_days(void) {
    const char* result = timeago(1676419200, 1704067200);
    ASSERT_STR_EQ(result, "1 year ago", "1 year ago - 320 days");
}

void test_timeago_1_year_547_days(void) {
    const char* result = timeago(1656806400, 1704067200);
    ASSERT_STR_EQ(result, "1 year ago", "1 year ago - 547 days");
}

void test_timeago_2_years_548_days(void) {
    const char* result = timeago(1656720000, 1704067200);
    ASSERT_STR_EQ(result, "2 years ago", "2 years ago - 548 days");
}

void test_timeago_5_years(void) {
    const char* result = timeago(1546300800, 1704067200);
    ASSERT_STR_EQ(result, "5 years ago", "5 years ago");
}

void test_timeago_future_just_now_30_seconds(void) {
    const char* result = timeago(1704067230, 1704067200);
    ASSERT_STR_EQ(result, "just now", "future - in just now (30 seconds)");
}

void test_timeago_future_in_1_minute(void) {
    const char* result = timeago(1704067260, 1704067200);
    ASSERT_STR_EQ(result, "in 1 minute", "future - in 1 minute");
}

void test_timeago_future_in_5_minutes(void) {
    const char* result = timeago(1704067500, 1704067200);
    ASSERT_STR_EQ(result, "in 5 minutes", "future - in 5 minutes");
}

void test_timeago_future_in_1_hour(void) {
    const char* result = timeago(1704070200, 1704067200);
    ASSERT_STR_EQ(result, "in 1 hour", "future - in 1 hour");
}

void test_timeago_future_in_3_hours(void) {
    const char* result = timeago(1704078000, 1704067200);
    ASSERT_STR_EQ(result, "in 3 hours", "future - in 3 hours");
}

void test_timeago_future_in_1_day(void) {
    const char* result = timeago(1704150000, 1704067200);
    ASSERT_STR_EQ(result, "in 1 day", "future - in 1 day");
}

void test_timeago_future_in_2_days(void) {
    const char* result = timeago(1704240000, 1704067200);
    ASSERT_STR_EQ(result, "in 2 days", "future - in 2 days");
}

void test_timeago_future_in_1_month(void) {
    const char* result = timeago(1706745600, 1704067200);
    ASSERT_STR_EQ(result, "in 1 month", "future - in 1 month");
}

void test_timeago_future_in_1_year(void) {
    const char* result = timeago(1735689600, 1704067200);
    ASSERT_STR_EQ(result, "in 1 year", "future - in 1 year");
}

/* ========================================================================
 * DURATION TESTS (26 tests)
 * ======================================================================== */

void test_duration_zero_seconds(void) {
    const char* result = duration(0, NULL);
    ASSERT_STR_EQ(result, "0 seconds", "zero seconds");
}

void test_duration_1_second(void) {
    const char* result = duration(1, NULL);
    ASSERT_STR_EQ(result, "1 second", "1 second");
}

void test_duration_45_seconds(void) {
    const char* result = duration(45, NULL);
    ASSERT_STR_EQ(result, "45 seconds", "45 seconds");
}

void test_duration_1_minute(void) {
    const char* result = duration(60, NULL);
    ASSERT_STR_EQ(result, "1 minute", "1 minute");
}

void test_duration_1_minute_30_seconds(void) {
    const char* result = duration(90, NULL);
    ASSERT_STR_EQ(result, "1 minute, 30 seconds", "1 minute 30 seconds");
}

void test_duration_2_minutes(void) {
    const char* result = duration(120, NULL);
    ASSERT_STR_EQ(result, "2 minutes", "2 minutes");
}

void test_duration_1_hour(void) {
    const char* result = duration(3600, NULL);
    ASSERT_STR_EQ(result, "1 hour", "1 hour");
}

void test_duration_1_hour_1_minute(void) {
    const char* result = duration(3661, NULL);
    ASSERT_STR_EQ(result, "1 hour, 1 minute", "1 hour 1 minute");
}

void test_duration_1_hour_30_minutes(void) {
    const char* result = duration(5400, NULL);
    ASSERT_STR_EQ(result, "1 hour, 30 minutes", "1 hour 30 minutes");
}

void test_duration_2_hours_30_minutes(void) {
    const char* result = duration(9000, NULL);
    ASSERT_STR_EQ(result, "2 hours, 30 minutes", "2 hours 30 minutes");
}

void test_duration_1_day(void) {
    const char* result = duration(86400, NULL);
    ASSERT_STR_EQ(result, "1 day", "1 day");
}

void test_duration_1_day_2_hours(void) {
    const char* result = duration(93600, NULL);
    ASSERT_STR_EQ(result, "1 day, 2 hours", "1 day 2 hours");
}

void test_duration_7_days(void) {
    const char* result = duration(604800, NULL);
    ASSERT_STR_EQ(result, "7 days", "7 days");
}

void test_duration_1_month(void) {
    const char* result = duration(2592000, NULL);
    ASSERT_STR_EQ(result, "1 month", "1 month (30 days)");
}

void test_duration_1_year(void) {
    const char* result = duration(31536000, NULL);
    ASSERT_STR_EQ(result, "1 year", "1 year (365 days)");
}

void test_duration_1_year_2_months(void) {
    const char* result = duration(36720000, NULL);
    ASSERT_STR_EQ(result, "1 year, 2 months", "1 year 2 months");
}

void test_duration_compact_1h_1m(void) {
    duration_options_t opts = {.compact = 1, .max_units = 2};
    const char* result = duration(3661, &opts);
    ASSERT_STR_EQ(result, "1h 1m", "compact - 1h 1m");
}

void test_duration_compact_2h_30m(void) {
    duration_options_t opts = {.compact = 1, .max_units = 2};
    const char* result = duration(9000, &opts);
    ASSERT_STR_EQ(result, "2h 30m", "compact - 2h 30m");
}

void test_duration_compact_1d_2h(void) {
    duration_options_t opts = {.compact = 1, .max_units = 2};
    const char* result = duration(93600, &opts);
    ASSERT_STR_EQ(result, "1d 2h", "compact - 1d 2h");
}

void test_duration_compact_45s(void) {
    duration_options_t opts = {.compact = 1, .max_units = 2};
    const char* result = duration(45, &opts);
    ASSERT_STR_EQ(result, "45s", "compact - 45s");
}

void test_duration_compact_0s(void) {
    duration_options_t opts = {.compact = 1, .max_units = 2};
    const char* result = duration(0, &opts);
    ASSERT_STR_EQ(result, "0s", "compact - 0s");
}

void test_duration_max_units_1_hours(void) {
    duration_options_t opts = {.compact = 0, .max_units = 1};
    const char* result = duration(3661, &opts);
    ASSERT_STR_EQ(result, "1 hour", "max_units 1 - hours only");
}

void test_duration_max_units_1_days(void) {
    duration_options_t opts = {.compact = 0, .max_units = 1};
    const char* result = duration(93600, &opts);
    ASSERT_STR_EQ(result, "1 day", "max_units 1 - days only");
}

void test_duration_max_units_3(void) {
    duration_options_t opts = {.compact = 0, .max_units = 3};
    const char* result = duration(93661, &opts);
    ASSERT_STR_EQ(result, "1 day, 2 hours, 1 minute", "max_units 3");
}

void test_duration_compact_max_units_1(void) {
    duration_options_t opts = {.compact = 1, .max_units = 1};
    const char* result = duration(9000, &opts);
    ASSERT_STR_EQ(result, "3h", "compact max_units 1");
}

void test_duration_error_negative(void) {
    const char* result = duration(-100, NULL);
    ASSERT_NULL(result, "error - negative seconds");
}

/* ========================================================================
 * PARSE_DURATION TESTS (31 tests)
 * ======================================================================== */

void test_parse_duration_compact_hours_minutes(void) {
    long result;
    int ret = parse_duration("2h30m", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "compact hours minutes");
    } else {
        printf("FAIL: compact hours minutes - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_compact_with_space(void) {
    long result;
    int ret = parse_duration("2h 30m", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "compact with space");
    } else {
        printf("FAIL: compact with space - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_compact_with_comma(void) {
    long result;
    int ret = parse_duration("2h, 30m", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "compact with comma");
    } else {
        printf("FAIL: compact with comma - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_verbose(void) {
    long result;
    int ret = parse_duration("2 hours 30 minutes", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "verbose");
    } else {
        printf("FAIL: verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_verbose_with_and(void) {
    long result;
    int ret = parse_duration("2 hours and 30 minutes", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "verbose with and");
    } else {
        printf("FAIL: verbose with and - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_verbose_with_comma_and(void) {
    long result;
    int ret = parse_duration("2 hours, and 30 minutes", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "verbose with comma and");
    } else {
        printf("FAIL: verbose with comma and - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_decimal_hours(void) {
    long result;
    int ret = parse_duration("2.5 hours", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "decimal hours");
    } else {
        printf("FAIL: decimal hours - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_decimal_compact(void) {
    long result;
    int ret = parse_duration("1.5h", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 5400, "decimal compact");
    } else {
        printf("FAIL: decimal compact - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_single_unit_minutes_verbose(void) {
    long result;
    int ret = parse_duration("90 minutes", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 5400, "single unit minutes verbose");
    } else {
        printf("FAIL: single unit minutes verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_single_unit_minutes_compact(void) {
    long result;
    int ret = parse_duration("90m", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 5400, "single unit minutes compact");
    } else {
        printf("FAIL: single unit minutes compact - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_single_unit_min(void) {
    long result;
    int ret = parse_duration("90min", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 5400, "single unit min");
    } else {
        printf("FAIL: single unit min - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_colon_h_mm(void) {
    long result;
    int ret = parse_duration("2:30", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "colon notation h:mm");
    } else {
        printf("FAIL: colon notation h:mm - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_colon_h_mm_ss(void) {
    long result;
    int ret = parse_duration("1:30:00", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 5400, "colon notation h:mm:ss");
    } else {
        printf("FAIL: colon notation h:mm:ss - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_colon_with_seconds(void) {
    long result;
    int ret = parse_duration("0:05:30", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 330, "colon notation with seconds");
    } else {
        printf("FAIL: colon notation with seconds - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_days_verbose(void) {
    long result;
    int ret = parse_duration("2 days", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 172800, "days verbose");
    } else {
        printf("FAIL: days verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_days_compact(void) {
    long result;
    int ret = parse_duration("2d", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 172800, "days compact");
    } else {
        printf("FAIL: days compact - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_weeks_verbose(void) {
    long result;
    int ret = parse_duration("1 week", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 604800, "weeks verbose");
    } else {
        printf("FAIL: weeks verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_weeks_compact(void) {
    long result;
    int ret = parse_duration("1w", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 604800, "weeks compact");
    } else {
        printf("FAIL: weeks compact - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_mixed_verbose(void) {
    long result;
    int ret = parse_duration("1 day, 2 hours, and 30 minutes", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 95400, "mixed verbose");
    } else {
        printf("FAIL: mixed verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_mixed_compact(void) {
    long result;
    int ret = parse_duration("1d 2h 30m", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 95400, "mixed compact");
    } else {
        printf("FAIL: mixed compact - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_seconds_only_verbose(void) {
    long result;
    int ret = parse_duration("45 seconds", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 45, "seconds only verbose");
    } else {
        printf("FAIL: seconds only verbose - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_seconds_compact_s(void) {
    long result;
    int ret = parse_duration("45s", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 45, "seconds compact s");
    } else {
        printf("FAIL: seconds compact s - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_seconds_compact_sec(void) {
    long result;
    int ret = parse_duration("45sec", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 45, "seconds compact sec");
    } else {
        printf("FAIL: seconds compact sec - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_hours_hr(void) {
    long result;
    int ret = parse_duration("2hr", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 7200, "hours hr");
    } else {
        printf("FAIL: hours hr - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_hours_hrs(void) {
    long result;
    int ret = parse_duration("2hrs", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 7200, "hours hrs");
    } else {
        printf("FAIL: hours hrs - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_minutes_mins(void) {
    long result;
    int ret = parse_duration("30mins", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 1800, "minutes mins");
    } else {
        printf("FAIL: minutes mins - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_case_insensitive(void) {
    long result;
    int ret = parse_duration("2H 30M", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "case insensitive");
    } else {
        printf("FAIL: case insensitive - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_whitespace_tolerance(void) {
    long result;
    int ret = parse_duration("  2 hours   30 minutes  ", &result);
    if (ret == 0) {
        ASSERT_LONG_EQ(result, 9000, "whitespace tolerance");
    } else {
        printf("FAIL: whitespace tolerance - parse error\n");
        tests_failed++;
    }
}

void test_parse_duration_error_empty(void) {
    long result;
    int ret = parse_duration("", &result);
    ASSERT_ERROR(ret, "error - empty string");
}

void test_parse_duration_error_no_units(void) {
    long result;
    int ret = parse_duration("hello world", &result);
    ASSERT_ERROR(ret, "error - no units");
}

void test_parse_duration_error_negative(void) {
    long result;
    int ret = parse_duration("-5 hours", &result);
    ASSERT_ERROR(ret, "error - negative");
}

void test_parse_duration_error_just_number(void) {
    long result;
    int ret = parse_duration("42", &result);
    ASSERT_ERROR(ret, "error - just number");
}

/* ========================================================================
 * HUMAN_DATE TESTS (19 tests)
 * ======================================================================== */

void test_human_date_today(void) {
    const char* result = human_date(1705276800, 1705276800);
    ASSERT_STR_EQ(result, "Today", "today");
}

void test_human_date_today_different_time(void) {
    const char* result = human_date(1705320000, 1705276800);
    ASSERT_STR_EQ(result, "Today", "today - same day different time");
}

void test_human_date_yesterday(void) {
    const char* result = human_date(1705190400, 1705276800);
    ASSERT_STR_EQ(result, "Yesterday", "yesterday");
}

void test_human_date_tomorrow(void) {
    const char* result = human_date(1705363200, 1705276800);
    ASSERT_STR_EQ(result, "Tomorrow", "tomorrow");
}

void test_human_date_last_sunday(void) {
    const char* result = human_date(1705190400, 1705276800);
    ASSERT_STR_EQ(result, "Yesterday", "last Sunday (1 day before Monday)");
}

void test_human_date_last_saturday(void) {
    const char* result = human_date(1705104000, 1705276800);
    ASSERT_STR_EQ(result, "Last Saturday", "last Saturday (2 days ago)");
}

void test_human_date_last_friday(void) {
    const char* result = human_date(1705017600, 1705276800);
    ASSERT_STR_EQ(result, "Last Friday", "last Friday (3 days ago)");
}

void test_human_date_last_thursday(void) {
    const char* result = human_date(1704931200, 1705276800);
    ASSERT_STR_EQ(result, "Last Thursday", "last Thursday (4 days ago)");
}

void test_human_date_last_wednesday(void) {
    const char* result = human_date(1704844800, 1705276800);
    ASSERT_STR_EQ(result, "Last Wednesday", "last Wednesday (5 days ago)");
}

void test_human_date_last_tuesday(void) {
    const char* result = human_date(1704758400, 1705276800);
    ASSERT_STR_EQ(result, "Last Tuesday", "last Tuesday (6 days ago)");
}

void test_human_date_last_monday_7_days(void) {
    const char* result = human_date(1704672000, 1705276800);
    ASSERT_STR_EQ(result, "January 8", "last Monday (7 days ago) - becomes date");
}

void test_human_date_this_tuesday(void) {
    const char* result = human_date(1705363200, 1705276800);
    ASSERT_STR_EQ(result, "Tomorrow", "this Tuesday (1 day future)");
}

void test_human_date_this_wednesday(void) {
    const char* result = human_date(1705449600, 1705276800);
    ASSERT_STR_EQ(result, "This Wednesday", "this Wednesday (2 days future)");
}

void test_human_date_this_thursday(void) {
    const char* result = human_date(1705536000, 1705276800);
    ASSERT_STR_EQ(result, "This Thursday", "this Thursday (3 days future)");
}

void test_human_date_this_sunday(void) {
    const char* result = human_date(1705795200, 1705276800);
    ASSERT_STR_EQ(result, "This Sunday", "this Sunday (6 days future)");
}

void test_human_date_next_monday_7_days(void) {
    const char* result = human_date(1705881600, 1705276800);
    ASSERT_STR_EQ(result, "January 22", "next Monday (7 days future) - becomes date");
}

void test_human_date_same_year_different_month(void) {
    const char* result = human_date(1709251200, 1705276800);
    ASSERT_STR_EQ(result, "March 1", "same year different month");
}

void test_human_date_same_year_end(void) {
    const char* result = human_date(1735603200, 1705276800);
    ASSERT_STR_EQ(result, "December 31", "same year end of year");
}

void test_human_date_previous_year(void) {
    const char* result = human_date(1672531200, 1705276800);
    ASSERT_STR_EQ(result, "January 1, 2023", "previous year");
}

void test_human_date_next_year(void) {
    const char* result = human_date(1736121600, 1705276800);
    ASSERT_STR_EQ(result, "January 6, 2025", "next year");
}

/* ========================================================================
 * DATE_RANGE TESTS (12 tests)
 * ======================================================================== */

void test_date_range_same_day(void) {
    const char* result = date_range(1705276800, 1705276800);
    ASSERT_STR_EQ(result, "January 15, 2024", "same day");
}

void test_date_range_same_day_different_times(void) {
    const char* result = date_range(1705276800, 1705320000);
    ASSERT_STR_EQ(result, "January 15, 2024", "same day different times");
}

void test_date_range_consecutive_days_same_month(void) {
    const char* result = date_range(1705276800, 1705363200);
    ASSERT_STR_EQ(result, "January 15–16, 2024", "consecutive days same month");
}

void test_date_range_same_month_range(void) {
    const char* result = date_range(1705276800, 1705881600);
    ASSERT_STR_EQ(result, "January 15–22, 2024", "same month range");
}

void test_date_range_same_year_different_months(void) {
    const char* result = date_range(1705276800, 1707955200);
    ASSERT_STR_EQ(result, "January 15 – February 15, 2024", "same year different months");
}

void test_date_range_different_years(void) {
    const char* result = date_range(1703721600, 1705276800);
    ASSERT_STR_EQ(result, "December 28, 2023 – January 15, 2024", "different years");
}

void test_date_range_full_year_span(void) {
    const char* result = date_range(1704067200, 1735603200);
    ASSERT_STR_EQ(result, "January 1 – December 31, 2024", "full year span");
}

void test_date_range_swapped_inputs(void) {
    const char* result = date_range(1705881600, 1705276800);
    ASSERT_STR_EQ(result, "January 15–22, 2024", "swapped inputs - should auto-correct");
}

void test_date_range_multi_year_span(void) {
    const char* result = date_range(1672531200, 1735689600);
    ASSERT_STR_EQ(result, "January 1, 2023 – January 1, 2025", "multi-year span");
}

/* ========================================================================
 * MAIN TEST RUNNER
 * ======================================================================== */

int main(void) {
    printf("Running whenwords test suite (125 tests)\n");
    printf("========================================\n\n");

    /* TIMEAGO TESTS */
    printf("--- TIMEAGO TESTS (37 tests) ---\n");
    test_timeago_just_now_identical();
    test_timeago_just_now_30_seconds();
    test_timeago_just_now_44_seconds();
    test_timeago_1_minute_45_seconds();
    test_timeago_1_minute_89_seconds();
    test_timeago_2_minutes_90_seconds();
    test_timeago_30_minutes();
    test_timeago_44_minutes();
    test_timeago_1_hour_45_minutes();
    test_timeago_1_hour_89_minutes();
    test_timeago_2_hours_90_minutes();
    test_timeago_5_hours();
    test_timeago_21_hours();
    test_timeago_1_day_22_hours();
    test_timeago_1_day_35_hours();
    test_timeago_2_days_36_hours();
    test_timeago_7_days();
    test_timeago_25_days();
    test_timeago_1_month_26_days();
    test_timeago_1_month_45_days();
    test_timeago_2_months_46_days();
    test_timeago_6_months();
    test_timeago_11_months_319_days();
    test_timeago_1_year_320_days();
    test_timeago_1_year_547_days();
    test_timeago_2_years_548_days();
    test_timeago_5_years();
    test_timeago_future_just_now_30_seconds();
    test_timeago_future_in_1_minute();
    test_timeago_future_in_5_minutes();
    test_timeago_future_in_1_hour();
    test_timeago_future_in_3_hours();
    test_timeago_future_in_1_day();
    test_timeago_future_in_2_days();
    test_timeago_future_in_1_month();
    test_timeago_future_in_1_year();
    printf("\n");

    /* DURATION TESTS */
    printf("--- DURATION TESTS (26 tests) ---\n");
    test_duration_zero_seconds();
    test_duration_1_second();
    test_duration_45_seconds();
    test_duration_1_minute();
    test_duration_1_minute_30_seconds();
    test_duration_2_minutes();
    test_duration_1_hour();
    test_duration_1_hour_1_minute();
    test_duration_1_hour_30_minutes();
    test_duration_2_hours_30_minutes();
    test_duration_1_day();
    test_duration_1_day_2_hours();
    test_duration_7_days();
    test_duration_1_month();
    test_duration_1_year();
    test_duration_1_year_2_months();
    test_duration_compact_1h_1m();
    test_duration_compact_2h_30m();
    test_duration_compact_1d_2h();
    test_duration_compact_45s();
    test_duration_compact_0s();
    test_duration_max_units_1_hours();
    test_duration_max_units_1_days();
    test_duration_max_units_3();
    test_duration_compact_max_units_1();
    test_duration_error_negative();
    printf("\n");

    /* PARSE_DURATION TESTS */
    printf("--- PARSE_DURATION TESTS (31 tests) ---\n");
    test_parse_duration_compact_hours_minutes();
    test_parse_duration_compact_with_space();
    test_parse_duration_compact_with_comma();
    test_parse_duration_verbose();
    test_parse_duration_verbose_with_and();
    test_parse_duration_verbose_with_comma_and();
    test_parse_duration_decimal_hours();
    test_parse_duration_decimal_compact();
    test_parse_duration_single_unit_minutes_verbose();
    test_parse_duration_single_unit_minutes_compact();
    test_parse_duration_single_unit_min();
    test_parse_duration_colon_h_mm();
    test_parse_duration_colon_h_mm_ss();
    test_parse_duration_colon_with_seconds();
    test_parse_duration_days_verbose();
    test_parse_duration_days_compact();
    test_parse_duration_weeks_verbose();
    test_parse_duration_weeks_compact();
    test_parse_duration_mixed_verbose();
    test_parse_duration_mixed_compact();
    test_parse_duration_seconds_only_verbose();
    test_parse_duration_seconds_compact_s();
    test_parse_duration_seconds_compact_sec();
    test_parse_duration_hours_hr();
    test_parse_duration_hours_hrs();
    test_parse_duration_minutes_mins();
    test_parse_duration_case_insensitive();
    test_parse_duration_whitespace_tolerance();
    test_parse_duration_error_empty();
    test_parse_duration_error_no_units();
    test_parse_duration_error_negative();
    test_parse_duration_error_just_number();
    printf("\n");

    /* HUMAN_DATE TESTS */
    printf("--- HUMAN_DATE TESTS (20 tests) ---\n");
    test_human_date_today();
    test_human_date_today_different_time();
    test_human_date_yesterday();
    test_human_date_tomorrow();
    test_human_date_last_sunday();
    test_human_date_last_saturday();
    test_human_date_last_friday();
    test_human_date_last_thursday();
    test_human_date_last_wednesday();
    test_human_date_last_tuesday();
    test_human_date_last_monday_7_days();
    test_human_date_this_tuesday();
    test_human_date_this_wednesday();
    test_human_date_this_thursday();
    test_human_date_this_sunday();
    test_human_date_next_monday_7_days();
    test_human_date_same_year_different_month();
    test_human_date_same_year_end();
    test_human_date_previous_year();
    test_human_date_next_year();
    printf("\n");

    /* DATE_RANGE TESTS */
    printf("--- DATE_RANGE TESTS (11 tests) ---\n");
    test_date_range_same_day();
    test_date_range_same_day_different_times();
    test_date_range_consecutive_days_same_month();
    test_date_range_same_month_range();
    test_date_range_same_year_different_months();
    test_date_range_different_years();
    test_date_range_full_year_span();
    test_date_range_swapped_inputs();
    test_date_range_multi_year_span();
    printf("\n");

    /* SUMMARY */
    printf("========================================\n");
    printf("Test Summary:\n");
    printf("  PASSED: %d\n", tests_passed);
    printf("  FAILED: %d\n", tests_failed);
    printf("  TOTAL:  %d\n", tests_passed + tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
