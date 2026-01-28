#include <stdio.h>
#include <time.h>
#include "whenwords.h"

int main() {
    printf("=== whenwords C Library Demo ===\n\n");

    time_t now = time(NULL);

    // 1. timeago examples
    printf("1. TIMEAGO - Relative time formatting\n");
    printf("   Now: %s\n", timeago(now, now));
    printf("   30 seconds ago: %s\n", timeago(now - 30, now));
    printf("   5 minutes ago: %s\n", timeago(now - 300, now));
    printf("   2 hours ago: %s\n", timeago(now - 7200, now));
    printf("   Yesterday: %s\n", timeago(now - 86400, now));
    printf("   Last week: %s\n", timeago(now - 7*86400, now));
    printf("   In 3 hours: %s\n", timeago(now + 10800, now));
    printf("\n");

    // 2. duration examples
    printf("2. DURATION - Format seconds as human-readable duration\n");
    printf("   90 seconds: %s\n", duration(90, NULL));
    printf("   1 hour 1 minute: %s\n", duration(3661, NULL));
    printf("   1 day 2 hours: %s\n", duration(93600, NULL));

    // Compact format
    duration_options_t compact = {.compact = 1, .max_units = 2};
    printf("   1 hour 1 minute (compact): %s\n", duration(3661, &compact));

    // Max units
    duration_options_t max1 = {.compact = 0, .max_units = 1};
    printf("   1 day 2 hours (max 1 unit): %s\n", duration(93600, &max1));
    printf("\n");

    // 3. parse_duration examples
    printf("3. PARSE_DURATION - Parse duration strings to seconds\n");
    long seconds;

    parse_duration("2h 30m", &seconds);
    printf("   \"2h 30m\" = %ld seconds\n", seconds);

    parse_duration("2 hours and 30 minutes", &seconds);
    printf("   \"2 hours and 30 minutes\" = %ld seconds\n", seconds);

    parse_duration("2.5 hours", &seconds);
    printf("   \"2.5 hours\" = %ld seconds\n", seconds);

    parse_duration("2:30", &seconds);
    printf("   \"2:30\" = %ld seconds\n", seconds);

    parse_duration("1 week", &seconds);
    printf("   \"1 week\" = %ld seconds\n", seconds);
    printf("\n");

    // 4. human_date examples
    printf("4. HUMAN_DATE - Contextual date strings\n");
    time_t today = now;
    time_t yesterday = now - 86400;
    time_t tomorrow = now + 86400;
    time_t last_week = now - 4*86400;
    time_t next_week = now + 4*86400;

    printf("   Today: %s\n", human_date(today, now));
    printf("   Yesterday: %s\n", human_date(yesterday, now));
    printf("   Tomorrow: %s\n", human_date(tomorrow, now));
    printf("   4 days ago: %s\n", human_date(last_week, now));
    printf("   In 4 days: %s\n", human_date(next_week, now));
    printf("\n");

    // 5. date_range examples
    printf("5. DATE_RANGE - Smart date range formatting\n");

    // Using specific timestamps for consistent examples
    time_t jan15 = 1705276800;  // Jan 15, 2024
    time_t jan22 = 1705881600;  // Jan 22, 2024
    time_t feb15 = 1707955200;  // Feb 15, 2024
    time_t dec28_2023 = 1703721600;  // Dec 28, 2023

    printf("   Same day: %s\n", date_range(jan15, jan15));
    printf("   Same month: %s\n", date_range(jan15, jan22));
    printf("   Different months: %s\n", date_range(jan15, feb15));
    printf("   Different years: %s\n", date_range(dec28_2023, jan15));
    printf("\n");

    // Error handling example
    printf("6. ERROR HANDLING\n");
    const char* error_result = duration(-100, NULL);
    if (error_result == NULL) {
        printf("   ✓ duration(-100) correctly returned NULL (error)\n");
    }

    if (parse_duration("", &seconds) != 0) {
        printf("   ✓ parse_duration(\"\") correctly returned error\n");
    }

    if (parse_duration("invalid text", &seconds) != 0) {
        printf("   ✓ parse_duration(\"invalid text\") correctly returned error\n");
    }
    printf("\n");

    printf("=== Demo Complete ===\n");
    return 0;
}
