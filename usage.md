# whenwords for C

人性化的時間格式化與解析。

## 安裝

將 `whenwords.h` 和 `whenwords.c` 複製到你的專案中。使用以下命令編譯：

```bash
gcc -o your_program your_program.c whenwords.c -lm
```

在你的程式碼中引入標頭檔：

```c
#include "whenwords.h"
```

## 快速開始

```c
#include <stdio.h>
#include <time.h>
#include "whenwords.h"

int main() {
    time_t now = time(NULL);
    time_t past = now - 3600;  // 1 hour ago

    // Relative time
    printf("%s\n", timeago(past, now));  // "1 hour ago"

    // Duration formatting
    printf("%s\n", duration(3661, NULL));  // "1 hour, 1 minute"

    // Parse duration string
    long seconds;
    parse_duration("2h 30m", &seconds);
    printf("%ld seconds\n", seconds);  // 9000 seconds

    // Contextual dates
    printf("%s\n", human_date(past, now));  // "Today" or similar

    // Date ranges
    time_t start = 1705276800;  // Jan 15, 2024
    time_t end = 1705881600;    // Jan 22, 2024
    printf("%s\n", date_range(start, end));  // "January 15–22, 2024"

    return 0;
}
```

## 函數

### timeago(timestamp, reference) → string

返回一個人類可讀的相對時間字串。

**函數簽名：**
```c
const char* timeago(time_t timestamp, time_t reference);
```

**參數：**
- `timestamp`：要格式化的時間（Unix 秒數）
- `reference`：用於比較的參考時間（Unix 秒數）

**返回值：** 包含格式化字串的靜態緩衝區

**範例：**
```c
time_t now = 1704067200;
timeago(now - 180, now);     // "3 minutes ago"
timeago(now + 7200, now);    // "in 2 hours"
timeago(now - 86400, now);   // "1 day ago"
```

**輸出範圍：**
- 0-44 秒："just now"
- 45-89 秒："1 minute ago"
- 90 秒 - 44 分鐘："{n} minutes ago"
- 45-89 分鐘："1 hour ago"
- 90 分鐘 - 21 小時："{n} hours ago"
- 22-35 小時："1 day ago"
- 36 小時 - 25 天："{n} days ago"
- 26-45 天："1 month ago"
- 46-319 天："{n} months ago"
- 320-547 天："1 year ago"
- 548+ 天："{n} years ago"

未來時間使用 "in {n} {units}" 格式。

---

### duration(seconds, options) → string

將以秒為單位的持續時間格式化為人類可讀的字串。

**函數簽名：**
```c
const char* duration(long seconds, const duration_options_t* options);
```

**參數：**
- `seconds`：非負的秒數
- `options`：指向選項結構的指標（傳入 NULL 使用預設值）

**選項結構：**
```c
typedef struct {
    int compact;      // 0 = verbose, 1 = compact
    int max_units;    // Maximum units to display (default: 2)
} duration_options_t;
```

**返回值：** 包含格式化字串的靜態緩衝區，錯誤時返回 NULL

**範例：**
```c
duration(3661, NULL);                                    // "1 hour, 1 minute"
duration(3661, &(duration_options_t){1, 2});            // "1h 1m"
duration(3661, &(duration_options_t){0, 1});            // "1 hour"
duration(0, NULL);                                       // "0 seconds"
duration(-100, NULL);                                    // NULL (error)
```

**單位：** years (365d)、months (30d)、days、hours、minutes、seconds

---

### parse_duration(string, result) → int

將人類書寫的持續時間字串解析為秒數。

**函數簽名：**
```c
int parse_duration(const char* str, long* result);
```

**參數：**
- `str`：要解析的持續時間字串
- `result`：用於儲存解析後秒數的指標

**返回值：** 成功時返回 0，錯誤時返回 -1

**接受的格式：**
- **緊湊格式：** "2h30m"、"2h 30m"、"2h, 30m"
- **完整格式：** "2 hours 30 minutes"、"2 hours and 30 minutes"
- **小數格式：** "2.5 hours"、"1.5h"
- **冒號格式：** "2:30" (h:mm)、"1:30:00" (h:mm:ss)
- **單一單位：** "90 minutes"、"90m"

**單位別名：**
- 秒：s, sec, secs, second, seconds
- 分鐘：m, min, mins, minute, minutes
- 小時：h, hr, hrs, hour, hours
- 天：d, day, days
- 週：w, wk, wks, week, weeks

**範例：**
```c
long result;
parse_duration("2h 30m", &result);              // result = 9000
parse_duration("90 minutes", &result);          // result = 5400
parse_duration("2.5 hours", &result);           // result = 9000
parse_duration("2:30", &result);                // result = 9000
parse_duration("", &result);                    // returns -1 (error)
```

---

### human_date(timestamp, reference) → string

返回一個符合上下文的日期字串。

**函數簽名：**
```c
const char* human_date(time_t timestamp, time_t reference);
```

**參數：**
- `timestamp`：要格式化的日期（Unix 秒數）
- `reference`：參考日期（Unix 秒數）

**返回值：** 包含格式化字串的靜態緩衝區

**範例：**
```c
time_t today = 1705276800;  // Jan 15, 2024 (Monday)
human_date(today, today);                    // "Today"
human_date(today - 86400, today);            // "Yesterday"
human_date(today + 86400, today);            // "Tomorrow"
human_date(today - 2*86400, today);          // "Last Saturday"
human_date(today + 2*86400, today);          // "This Wednesday"
human_date(1709251200, today);               // "March 1" (same year)
human_date(1672531200, today);               // "January 1, 2023" (different year)
```

**輸出格式：**
- 同一天："Today"
- 前一天："Yesterday"
- 後一天："Tomorrow"
- 過去 2-6 天："Last {weekday}"
- 未來 2-6 天："This {weekday}"
- 同年份："{Month} {day}"
- 不同年份："{Month} {day}, {year}"

---

### date_range(start, end) → string

使用智慧縮寫格式化日期範圍。

**函數簽名：**
```c
const char* date_range(time_t start, time_t end);
```

**參數：**
- `start`：起始時間戳記（Unix 秒數）
- `end`：結束時間戳記（Unix 秒數）

**返回值：** 包含格式化字串的靜態緩衝區

**注意：** 如果 `start > end`，它們會自動交換。

**範例：**
```c
date_range(1705276800, 1705276800);    // "January 15, 2024" (same day)
date_range(1705276800, 1705881600);    // "January 15–22, 2024" (same month)
date_range(1705276800, 1707955200);    // "January 15 – February 15, 2024" (same year)
date_range(1703721600, 1705276800);    // "December 28, 2023 – January 15, 2024" (different years)
```

**格式規則：**
- 同一天："{Month} {day}, {year}"
- 同一月："{Month} {day}–{day}, {year}"
- 同一年："{Month} {day} – {Month} {day}, {year}"
- 不同年份："{Month} {day}, {year} – {Month} {day}, {year}"

---

## 錯誤處理

函數以不同方式返回錯誤：

| 函數 | 錯誤指示 |
|----------|-----------------|
| `timeago` | 永不錯誤（所有輸入均有效） |
| `duration` | 對於負秒數返回 NULL |
| `parse_duration` | 對於無效/空字串返回 -1 |
| `human_date` | 永不錯誤（所有輸入均有效） |
| `date_range` | 永不錯誤（必要時自動交換） |

**錯誤處理範例：**
```c
// duration errors
const char* result = duration(-100, NULL);
if (result == NULL) {
    fprintf(stderr, "Error: negative duration\n");
}

// parse_duration errors
long seconds;
if (parse_duration("invalid", &seconds) != 0) {
    fprintf(stderr, "Error: could not parse duration\n");
}
```

---

## 接受的型別

所有函數對時間戳記接受 `time_t`（Unix 秒數）。這是 C 語言表示時間的標準型別，以 1970 年 1 月 1 日 UTC 以來的秒數表示。

**取得當前時間：**
```c
#include <time.h>

time_t now = time(NULL);
```

**建立特定時間戳記：**
```c
// Using struct tm
struct tm tm = {0};
tm.tm_year = 2024 - 1900;  // Years since 1900
tm.tm_mon = 0;              // January (0-11)
tm.tm_mday = 1;             // Day 1
tm.tm_hour = 0;
tm.tm_min = 0;
tm.tm_sec = 0;
time_t timestamp = timegm(&tm);  // UTC (or mktime for local time)
```

---

## 執行緒安全

**警告：** 此函式庫使用靜態緩衝區作為返回值。它**不是執行緒安全的**。如果你需要執行緒安全：

1. 使用互斥鎖保護函數呼叫
2. 在呼叫其他函數之前立即複製返回的字串
3. 僅從單一執行緒使用此函式庫

**安全使用範例：**
```c
const char* result = timeago(past, now);
char buffer[256];
strncpy(buffer, result, sizeof(buffer) - 1);
buffer[sizeof(buffer) - 1] = '\0';
// Now 'buffer' contains a safe copy
```

---

## 編譯

此函式庫需要數學函式庫（`-lm`）來執行四捨五入運算。

**編譯命令：**
```bash
gcc -o program program.c whenwords.c -lm
```

**啟用最佳化：**
```bash
gcc -O2 -o program program.c whenwords.c -lm
```

**啟用警告：**
```bash
gcc -Wall -Wextra -o program program.c whenwords.c -lm
```
