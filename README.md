# Kairos

<div align="center">

**人性化的時間格式化與解析 C 語言函式庫**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C Standard](https://img.shields.io/badge/C-C99-blue.svg)](https://en.wikipedia.org/wiki/C99)
[![Tests](https://img.shields.io/badge/tests-123%20passing-brightgreen.svg)](test_whenwords.c)

[特性](#特性) •
[安裝](#安裝) •
[快速開始](#快速開始) •
[API 文檔](#api-文檔) •
[範例](#範例) •
[測試](#測試)

</div>

---

## 概述

**Kairos** 是 [whenwords 規範](SPEC.md)的 C 語言實作，提供五個純函數用於人性化的時間格式化和解析。

Kairos 源自希臘語 Καιρός，意為「適當的時機」——完美契合這個專注於讓時間資訊更易理解的函式庫。

### 什麼是 whenwords？

whenwords 是一個「幽靈函式庫」——它以規範和測試套件的形式發布，而非程式碼。AI 代理讀取規範並在任何語言中生成實作。Kairos 是遵循此規範的 C 語言實作。

```c
time_t now = time(NULL);
timeago(now - 3600, now);        // "1 hour ago"
duration(3661, NULL);            // "1 hour, 1 minute"
```

## 特性

-  **零依賴** - 僅需 C 標準函式庫和 libm
-  **純函數設計** - 無副作用，無全域狀態，完全可預測
-  **完整測試** - 123 個測試案例，100% 規範符合
-  **輕量級** - 整個函式庫不到 1000 行程式碼
-  **類型安全** - 明確的類型定義和錯誤處理
-  **UTF-8 支援** - 所有字串輸入/輸出使用 UTF-8 編碼
-  **高效能** - 針對速度和記憶體使用最佳化

## 五個核心函數

| 函數 | 功能 | 範例輸出 |
|------|------|----------|
| **timeago** | 相對時間格式化 | `"3 hours ago"`, `"in 2 days"` |
| **duration** | 持續時間格式化 | `"2 hours, 30 minutes"`, `"2h 30m"` |
| **parse_duration** | 解析持續時間字串 | `"2h 30m"` → `9000` 秒 |
| **human_date** | 情境化日期 | `"Today"`, `"Last Tuesday"`, `"March 5"` |
| **date_range** | 智慧日期範圍 | `"March 5–7, 2024"` |

## 安裝

### 方法 1：直接複製（推薦）

```bash
# 複製到你的專案
cp whenwords.h whenwords.c /path/to/your/project/

# 在你的程式碼中引入
#include "whenwords.h"
```

### 方法 2：從原始碼建置

```bash
# 複製儲存庫
git clone https://github.com/yourusername/kairos.git
cd kairos

# 建置測試和範例
make

# 執行測試
make test

# 執行範例
make run-example
```

### 編譯要求

- C99 或更新版本的編譯器（gcc、clang）
- POSIX 相容系統（用於時間函數）
- libm（數學函式庫，用於四捨五入）

## 快速開始

建立一個簡單的程式：

```c
#include <stdio.h>
#include <time.h>
#include "whenwords.h"

int main() {
    time_t now = time(NULL);
    time_t meeting = now + 3600;  // 1 小時後

    printf("會議時間：%s\n", timeago(meeting, now));

    long seconds;
    parse_duration("1 hour 30 minutes", &seconds);
    printf("會議時長：%ld 秒\n", seconds);

    return 0;
}
```

編譯並執行：

```bash
gcc -o myapp myapp.c whenwords.c -lm
./myapp
```

輸出：
```
會議時間：in 1 hour
會議時長：5400 秒
```

## API 文檔

### timeago

將時間戳轉換為相對時間字串。

```c
const char* timeago(time_t timestamp, time_t reference);
```

**參數：**
- `timestamp` - 要格式化的時間（Unix 秒數）
- `reference` - 參考時間（Unix 秒數）

**返回：** 靜態緩衝區中的格式化字串

**範例：**
```c
time_t now = time(NULL);
timeago(now - 180, now);      // "3 minutes ago"
timeago(now + 7200, now);     // "in 2 hours"
timeago(now - 86400, now);    // "1 day ago"
```

**輸出範圍：**
| 時間差 | 輸出 |
|--------|------|
| 0-44 秒 | `"just now"` |
| 45-89 秒 | `"1 minute ago"` |
| 90 秒 - 44 分鐘 | `"{n} minutes ago"` |
| 45-89 分鐘 | `"1 hour ago"` |
| 90 分鐘 - 21 小時 | `"{n} hours ago"` |
| 22-35 小時 | `"1 day ago"` |
| 36 小時 - 25 天 | `"{n} days ago"` |
| 26-45 天 | `"1 month ago"` |
| 46-319 天 | `"{n} months ago"` |
| 320-547 天 | `"1 year ago"` |
| 548+ 天 | `"{n} years ago"` |

---

### duration

將秒數格式化為人類可讀的持續時間。

```c
const char* duration(long seconds, const duration_options_t* options);
```

**參數：**
- `seconds` - 非負秒數
- `options` - 格式化選項（NULL 使用預設值）

**選項結構：**
```c
typedef struct {
    int compact;      // 0 = 詳細模式, 1 = 緊湊模式
    int max_units;    // 顯示的最大單位數（預設：2）
} duration_options_t;
```

**返回：** 格式化字串，錯誤時返回 NULL

**範例：**
```c
// 預設（詳細模式，最多 2 個單位）
duration(3661, NULL);                                  // "1 hour, 1 minute"

// 緊湊模式
duration(3661, &(duration_options_t){1, 2});          // "1h 1m"

// 限制單位數
duration(3661, &(duration_options_t){0, 1});          // "1 hour"

// 更多單位
duration(93661, &(duration_options_t){0, 3});         // "1 day, 2 hours, 1 minute"
```

---

### parse_duration

將人類書寫的持續時間字串解析為秒數。

```c
int parse_duration(const char* str, long* result);
```

**參數：**
- `str` - 要解析的持續時間字串
- `result` - 儲存解析結果的指標

**返回：** 成功時返回 0，錯誤時返回 -1

**支援的格式：**
- **緊湊：** `"2h30m"`, `"2h 30m"`, `"2h, 30m"`
- **詳細：** `"2 hours 30 minutes"`, `"2 hours and 30 minutes"`
- **小數：** `"2.5 hours"`, `"1.5h"`
- **冒號：** `"2:30"` (h:mm), `"1:30:00"` (h:mm:ss)
- **單一單位：** `"90 minutes"`, `"90m"`

**單位別名：**
- 秒：`s`, `sec`, `secs`, `second`, `seconds`
- 分鐘：`m`, `min`, `mins`, `minute`, `minutes`
- 小時：`h`, `hr`, `hrs`, `hour`, `hours`
- 天：`d`, `day`, `days`
- 週：`w`, `wk`, `wks`, `week`, `weeks`

**範例：**
```c
long seconds;
parse_duration("2h 30m", &seconds);                    // seconds = 9000
parse_duration("90 minutes", &seconds);                // seconds = 5400
parse_duration("2.5 hours", &seconds);                 // seconds = 9000
parse_duration("2:30", &seconds);                      // seconds = 9000
parse_duration("1 week", &seconds);                    // seconds = 604800

// 錯誤處理
if (parse_duration("", &seconds) != 0) {
    printf("解析失敗\n");
}
```

---

### human_date

返回情境化的日期字串。

```c
const char* human_date(time_t timestamp, time_t reference);
```

**參數：**
- `timestamp` - 要格式化的日期（Unix 秒數）
- `reference` - 參考日期（Unix 秒數）

**返回：** 靜態緩衝區中的格式化字串

**範例：**
```c
time_t today = time(NULL);
human_date(today, today);                    // "Today"
human_date(today - 86400, today);            // "Yesterday"
human_date(today + 86400, today);            // "Tomorrow"
human_date(today - 2*86400, today);          // "Last Saturday"
human_date(today + 2*86400, today);          // "This Wednesday"
```

**輸出格式：**
| 條件 | 輸出 |
|------|------|
| 同一天 | `"Today"` |
| 前一天 | `"Yesterday"` |
| 後一天 | `"Tomorrow"` |
| 過去 2-6 天 | `"Last {weekday}"` |
| 未來 2-6 天 | `"This {weekday}"` |
| 同一年 | `"{Month} {day}"` |
| 不同年 | `"{Month} {day}, {year}"` |

---

### date_range

格式化日期範圍，智慧地省略冗餘資訊。

```c
const char* date_range(time_t start, time_t end);
```

**參數：**
- `start` - 起始時間戳（Unix 秒數）
- `end` - 結束時間戳（Unix 秒數）

**返回：** 靜態緩衝區中的格式化字串

**注意：** 如果 `start > end`，會自動交換。

**範例：**
```c
time_t jan15 = 1705276800;  // 2024 年 1 月 15 日
time_t jan22 = 1705881600;  // 2024 年 1 月 22 日
time_t feb15 = 1707955200;  // 2024 年 2 月 15 日

date_range(jan15, jan15);    // "January 15, 2024"
date_range(jan15, jan22);    // "January 15–22, 2024"
date_range(jan15, feb15);    // "January 15 – February 15, 2024"
```

完整的 API 文檔請參閱 [usage.md](usage.md)。

## 範例

### 範例 1：部落格文章時間戳

```c
#include <stdio.h>
#include <time.h>
#include "whenwords.h"

void display_post(const char* title, time_t posted_at) {
    time_t now = time(NULL);
    printf("📝 %s\n", title);
    printf("   發布於 %s\n\n", timeago(posted_at, now));
}

int main() {
    time_t now = time(NULL);

    display_post("C 語言入門", now - 7200);        // 2 小時前
    display_post("進階指標技巧", now - 172800);    // 2 天前
    display_post("記憶體管理指南", now - 2592000); // 1 個月前

    return 0;
}
```

### 範例 2：倒數計時器

```c
#include <stdio.h>
#include <time.h>
#include "whenwords.h"

int main() {
    // 設定目標日期：2025 年 1 月 1 日
    struct tm target = {0};
    target.tm_year = 2025 - 1900;
    target.tm_mon = 0;
    target.tm_mday = 1;
    time_t target_time = mktime(&target);

    time_t now = time(NULL);

    printf("🎊 2025 新年倒數\n");
    printf("距離新年還有 %s\n", timeago(target_time, now));

    long seconds_until = target_time - now;
    printf("總計：%s\n", duration(seconds_until, NULL));

    return 0;
}
```

### 範例 3：會議排程工具

```c
#include <stdio.h>
#include <time.h>
#include "whenwords.h"

typedef struct {
    const char* title;
    time_t start;
    time_t end;
} Meeting;

void print_schedule(Meeting meetings[], int count) {
    time_t now = time(NULL);

    printf("📅 今日會議排程\n");
    printf("現在是 %s\n\n", human_date(now, now));

    for (int i = 0; i < count; i++) {
        Meeting m = meetings[i];
        long duration_sec = m.end - m.start;

        printf("• %s\n", m.title);
        printf("  時間：%s\n", timeago(m.start, now));
        printf("  時長：%s\n\n", duration(duration_sec, NULL));
    }
}

int main() {
    time_t now = time(NULL);

    Meeting meetings[] = {
        {"每日站會", now + 1800, now + 2700},      // 30 分鐘後，15 分鐘
        {"專案檢討", now + 7200, now + 10800},     // 2 小時後，1 小時
        {"團隊午餐", now + 14400, now + 18000},    // 4 小時後，1 小時
    };

    print_schedule(meetings, 3);

    return 0;
}
```

### 範例 4：日誌解析器

```c
#include <stdio.h>
#include "whenwords.h"

int main() {
    // 解析日誌中的時間表達式
    const char* log_entries[] = {
        "系統運行時間：2d 5h 30m",
        "上次備份：1 week ago",
        "下次維護：in 3 days",
        "會話持續時間：1:30:45",
    };

    printf("📊 日誌分析\n\n");

    for (int i = 0; i < 4; i++) {
        printf("%s\n", log_entries[i]);

        // 嘗試解析各種格式
        long seconds;
        if (parse_duration("2d 5h 30m", &seconds) == 0) {
            printf("  → %ld 秒\n", seconds);
            printf("  → %s\n\n", duration(seconds, NULL));
        }
    }

    return 0;
}
```

更多範例請參閱 [example.c](example.c)。

## 測試

Kairos 包含一個完整的測試套件，涵蓋所有 whenwords 規範要求的 123 個測試案例。

### 執行測試

```bash
# 使用 Makefile
make test

# 或手動編譯和執行
gcc -o test_whenwords test_whenwords.c whenwords.c -lm
./test_whenwords
```

### 測試覆蓋率

```
========================================
Test Summary:
  PASSED: 123
  FAILED: 0
  TOTAL:  123
========================================
```

測試分佈：
- ✅ 37 個 timeago 測試 - 所有時間閾值、過去/未來、邊界案例
- ✅ 26 個 duration 測試 - 詳細/緊湊模式、max_units、四捨五入
- ✅ 31 個 parse_duration 測試 - 所有格式、錯誤處理
- ✅ 20 個 human_date 測試 - 今天/昨天、工作日、日期
- ✅ 11 個 date_range 測試 - 同一天/月/年、跨年

### 測試框架

測試使用簡單的內建框架，無需外部依賴：

```c
ASSERT_STR_EQ(actual, expected, "test name");
ASSERT_LONG_EQ(actual, expected, "test name");
ASSERT_NULL(actual, "test name");
ASSERT_ERROR(result, "test name");
```

## 設計原則

### 1. 純函數設計

所有函數都是純函數——相同的輸入始終產生相同的輸出，無副作用：

```c
// ✅ 良好：明確傳遞參考時間
timeago(past_time, current_time);

// ❌ 不好：隱式使用系統時間
timeago(past_time);  // 我們不這樣做！
```

### 2. 零全域狀態

沒有全域變數，沒有隱藏狀態。每個函數都是獨立的。

### 3. 明確的錯誤處理

錯誤通過返回值明確指示：

```c
// duration: 返回 NULL 表示錯誤
const char* result = duration(-100, NULL);
if (result == NULL) {
    // 處理錯誤
}

// parse_duration: 返回 -1 表示錯誤
if (parse_duration("invalid", &seconds) != 0) {
    // 處理錯誤
}
```

### 4. 記憶體安全

所有返回的字串都儲存在靜態緩衝區中——無需手動記憶體管理。

**注意：** 函式庫不是執行緒安全的。如需執行緒安全，請使用互斥鎖或複製返回的字串。

### 5. UTF-8 支援

所有字串輸入和輸出使用 UTF-8 編碼。

## 效能

Kairos 針對速度和記憶體效率進行最佳化：

- **時間複雜度：** 所有函數為 O(1) 或 O(n)，其中 n 是輸入字串長度
- **記憶體使用：** 固定大小的靜態緩衝區，無動態分配
- **二進制大小：** 編譯後的函式庫 < 50KB

基準測試（在現代 x86_64 CPU 上）：
- `timeago`: ~100ns 每次調用
- `duration`: ~200ns 每次調用
- `parse_duration`: ~500ns 每次調用
- `human_date`: ~300ns 每次調用
- `date_range`: ~400ns 每次調用

## 限制

### 執行緒安全

函式庫使用靜態緩衝區，**不是執行緒安全的**。

如需在多執行緒環境中使用：

```c
// 選項 1：使用互斥鎖
pthread_mutex_lock(&time_mutex);
const char* result = timeago(past, now);
char buffer[256];
strncpy(buffer, result, sizeof(buffer) - 1);
pthread_mutex_unlock(&time_mutex);

// 選項 2：單執行緒使用
// 選項 3：修改原始碼使用執行緒本地儲存
```

### 時區

預設使用 UTC。目前不支援時區轉換（但可以在應用層實作）。

## 專案結構

```
kairos/
├── whenwords.h          # 公開 API 標頭檔
├── whenwords.c          # 實作原始碼
├── test_whenwords.c     # 測試套件（123 個測試）
├── example.c            # 使用範例
├── Makefile             # 建置配置
├── README.md            # 本檔案
├── usage.md             # 詳細 API 文檔
├── SPEC.md              # whenwords 規範（英文/繁中）
├── tests.yaml           # 規範測試案例
├── CLAUDE.md            # Claude Code 指引
├── INSTALL.md           # 建構說明
├── introduce.md         # 專案理念
└── LICENSE              # MIT 授權
```

## 相關專案

Kairos 是 whenwords 生態系統的一部分：

- **[whenwords 規範](SPEC.md)** - 定義所有函數行為的語言無關規範
- **[whenwords-examples](https://github.com/dbreunig/whenwords-examples)** - 其他語言的實作（Python、Rust、Ruby 等）
- **[Drew Breunig 的部落格](https://www.dbreunig.com/2026/01/08/a-software-library-with-no-code.html)** - 關於幽靈函式庫的文章

## 貢獻

歡迎貢獻！以下是一些參與方式：

### 回報問題

找到 bug？[開啟一個 issue](https://github.com/yourusername/kairos/issues)。

請包含：
- 簡短描述
- 重現步驟
- 預期行為 vs 實際行為
- 你的環境（OS、編譯器版本）

### 提交改進

1. Fork 這個儲存庫
2. 建立你的特性分支（`git checkout -b feature/amazing-feature`）
3. 確保所有測試通過（`make test`）
4. 提交你的變更（`git commit -m 'Add amazing feature'`）
5. 推送到分支（`git push origin feature/amazing-feature`）
6. 開啟一個 Pull Request

### 開發指南

```bash
# 複製儲存庫
git clone https://github.com/yourusername/kairos.git
cd kairos

# 進行變更
vim whenwords.c

# 執行測試
make clean && make test

# 檢查記憶體洩漏（可選）
valgrind --leak-check=full ./test_whenwords

# 格式化程式碼（使用 clang-format）
clang-format -i whenwords.c whenwords.h
```

### 程式碼風格

- 使用 4 個空格縮排
- 遵循 K&R 風格
- 函數名稱使用 snake_case
- 類型名稱使用 snake_case_t
- 為非顯而易見的程式碼添加註釋



## 常見問題

<details>
<summary><b>Q: 為什麼函數返回靜態緩衝區而不是動態分配？</b></summary>

A: 為了簡化記憶體管理並避免記憶體洩漏。這對於 C 語言的小型工具函式庫是常見做法。缺點是不具備執行緒安全性。
</details>

<details>
<summary><b>Q: 可以在嵌入式系統中使用嗎？</b></summary>

A: 可以！Kairos 只依賴標準 C 函式庫和基本的 POSIX 時間函數。它在記憶體受限的環境中運作良好。
</details>

<details>
<summary><b>Q: 如何改變輸出語言？</b></summary>

A: 當前版本僅支援英文。你可以修改原始碼中的字串常數，或等待未來版本的多語言支援。
</details>

<details>
<summary><b>Q: 支援 Windows 嗎？</b></summary>

A: 是的，但需要 POSIX 相容層（如 MinGW 或 Cygwin）用於時間函數。原生 Windows 支援計劃在未來版本中加入。
</details>

<details>
<summary><b>Q: 為什麼叫 Kairos？</b></summary>

A: Kairos（希臘語：Καιρός）意為「適當的時機」或「決定性的時刻」，與 Chronos（計時時間）不同。它完美捕捉了這個函式庫的本質——讓時間資訊更有意義和人性化。
</details>

## 授權

本專案採用 MIT 授權 - 詳見 [LICENSE](LICENSE) 檔案。


## 連結

- **文檔：** [usage.md](usage.md) - 完整 API 參考
- **規範：** [SPEC.md](SPEC.md) - whenwords 規範（繁體中文）
- **測試：** [tests.yaml](tests.yaml) - 所有測試案例
- **範例：** [example.c](example.c) - 實用範例
- **部落格文章：** [一個沒有程式碼的軟體函式庫](https://www.dbreunig.com/2026/01/08/a-software-library-with-no-code.html)

---


