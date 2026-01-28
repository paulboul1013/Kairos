# whenwords 規範 v0.1.0

## 概述

whenwords 是一個用於人性化時間格式化和解析的函式庫。它將時間戳轉換為可讀字串，例如「3 hours ago」，並將持續時間字串（如「2h 30m」）解析為秒數。

所有函數都是純函數——沒有副作用、沒有 I/O、不存取系統時鐘。參考時間戳始終明確傳遞。

## 設計原則

1. **僅使用純函數。** 沒有副作用、不存取系統時鐘、沒有 I/O。當前時間始終明確傳遞。

2. **時間戳使用 Unix 秒數。** 在內部，所有函數都使用 Unix 時間戳（自 1970-01-01 UTC 以來的秒數）。為了方便起見，實作也應接受語言原生的日期時間類型。

3. **字串使用 UTF-8 編碼。** 所有字串輸入和輸出都是 UTF-8 編碼。

4. **僅支援英文（v0.1）。** 此版本僅輸出英文字串。未來版本可能會加入區域設定支援。除非規範明確定義，否則不要實作國際化。

5. **確定性。** 給定相同的輸入，函數始終回傳相同的輸出。沒有隨機性、沒有依賴環境的行為。

---

## 輸出結構

生成使用和測試函式庫所需的最小檔案集。不要建立套件發佈的腳手架。

**需要生成的檔案：**
- 函式庫原始碼檔案
- 測試檔案
- usage.md

**不需要生成的檔案：**
- setup.py、包含建置/發佈元資料的 pyproject.toml（Python）
- 可發佈的 Cargo.toml 欄位，如 description、license、repository、keywords（Rust——僅保留 `[package]` name、version、edition）
- 包含發佈配置的 package.json（Node）
- gemspec 檔案（Ruby）
- 包含指向儲存庫的模組路徑的 go.mod（Go——使用簡單的本地模組名稱）
- 任何 CI/CD 配置、GitHub Actions 等

目標是建立一個可以複製到專案中的可用實作，而不是一個可發佈的套件。

---

## 類型約定

由於本規範針對多種語言，類型以抽象方式描述：

| 規範類型 | 含義 | 範例 |
|-----------|---------|----------|
| `timestamp` | Unix 秒數（整數或浮點數）或 ISO 8601 字串或語言原生日期時間 | `1704067200`、`"2024-01-01T00:00:00Z"`、`Date`、`datetime` |
| `number` | 適當的整數或浮點數 | `3600`、`3600.5` |
| `string` | UTF-8 文字 | `"2 hours ago"` |
| `options` | 語言慣用的選項物件 | `{compact: true}`、`Options { compact: true }` |
| `error` | 語言慣用的錯誤 | `ValueError`、`Err(...)`、`null`、`throw` |

### 時間戳正規化

當函數接收 `timestamp` 時：
1. 如果是整數/浮點數：視為 Unix 秒數
2. 如果是 ISO 8601 字串：解析為 Unix 秒數（如果無效則錯誤）
3. 如果是語言原生日期時間：轉換為 Unix 秒數

實作可以接受毫秒（如果有清楚的文件說明），但規範測試案例使用秒數。

---

## 錯誤處理

錯誤應以目標語言的慣用方式報告：

| 語言 | 錯誤風格 |
|----------|-------------|
| Python | 引發 `ValueError` 並附上描述性訊息 |
| TypeScript | 拋出 `Error` 或回傳 `null`（記錄使用哪一種） |
| Rust | 回傳 `Result<T, ParseError>` |
| Go | 回傳 `(value, error)` 元組 |
| Java | 拋出 `IllegalArgumentException` |

**各函數的錯誤條件：**

| 函數 | 錯誤條件 |
|----------|------------|
| `timeago` | 無效的時間戳格式 |
| `duration` | 負秒數、NaN、無限大 |
| `parse_duration` | 空字串、無法解析的輸入、負結果 |
| `human_date` | 無效的時間戳格式 |
| `date_range` | 無效的時間戳格式 |

如有疑問，在輸入上要寬鬆（接受合理的變化），在輸出上要嚴格（始終回傳符合規範的字串）。

---

## 時區處理

**對於相對函數（`timeago`、`duration`、`parse_duration`）：** 時區無關緊要。這些函數操作時間戳之間的持續時間。

**對於日曆函數（`human_date`、`date_range`）：**
- 時間戳是時間中的瞬間（UTC）
- 輸出取決於該瞬間落在哪個日曆日
- 預設情況下，以 **UTC** 解釋時間戳
- 實作可以加入可選的 `timezone` 參數
- 如果加入時區支援，使用 IANA 時區名稱（`America/New_York`）

規範測試假設使用 UTC。支援時區的實作在使用 UTC 時仍必須通過所有規範測試。

---

## 四捨五入和邊界

### timeago 閾值

閾值以下界的 `>=` 評估：

```
0 <= diff < 45 秒        → "just now"
45 <= diff < 90 秒       → "1 minute ago"
90 秒 <= diff < 45 分鐘  → "{n} minutes ago"（四捨五入）
...
```

計算 `n` 時，四捨五入到最接近的整數。使用向上捨入（2.5 → 3，2.4 → 2）。

### duration 四捨五入

當 `max_units` 截斷輸出時，對最小顯示單位進行四捨五入：
- `duration(3659)` 使用預設 max_units=2 → "1 hour"（59 秒向下捨入）
- `duration(3690)` 使用 max_units=1 → "1 hour"（90 秒 = 1.5 分鐘，四捨五入為 2，但我們只顯示小時，四捨五入為 1）

四捨五入應用於*顯示*，而不是中間計算。

### 單複數

- 任何單位的 1：單數（"1 minute"、"1 hour"、"1 day"）
- 任何單位的 0 或 2+：複數（"0 seconds"、"2 minutes"、"5 hours"）

---

## 函數

### timeago(timestamp, reference?) → string

回傳人性化的相對時間字串。

**參數：**
- `timestamp`：Unix 時間戳（秒數）或 ISO 8601 字串
- `reference`：可選。如果省略則預設為 `timestamp`（回傳 "just now"）。在實際使用中，呼叫者傳遞當前時間。

**行為：**

| 條件 | 輸出 |
|-----------|--------|
| 0–44 秒 | "just now" |
| 45–89 秒 | "1 minute ago" |
| 90 秒 – 44 分鐘 | "{n} minutes ago" |
| 45–89 分鐘 | "1 hour ago" |
| 90 分鐘 – 21 小時 | "{n} hours ago" |
| 22–35 小時 | "1 day ago" |
| 36 小時 – 25 天 | "{n} days ago" |
| 26–45 天 | "1 month ago" |
| 46 天 – 319 天 | "{n} months ago" |
| 320–547 天 | "1 year ago" |
| 548+ 天 | "{n} years ago" |

未來時間使用 "in {n} {units}" 而不是 "{n} {units} ago"。

**理由：** 選擇閾值是為了讓輸出永遠不會感覺錯誤。「2 days ago」永遠不應該描述 47 小時前的事情（感覺像昨天）。45 秒的 "just now" 視窗防止 UI 顯示「1 second ago」時的抖動。

**邊界案例：**
- 相同的時間戳 → "just now"
- 負差值（未來） → "in 3 hours"
- 非常大的值 → 上限為年，不溢位

---

### duration(seconds, options?) → string

格式化持續時間（不是相對於現在）。

**參數：**
- `seconds`：非負數
- `options`：包含可選欄位的物件：
  - `compact`：布林值（預設為 false）。如果為 true，使用「2h 34m」樣式。
  - `max_units`：整數（預設為 2）。要顯示的最大單位數。

**行為：**
- 單位：年（365 天）、月（30 天）、天、小時、分鐘、秒
- 僅顯示非零單位
- 對最小顯示單位進行四捨五入

**範例：**
- `duration(3661)` → "1 hour, 1 minute"
- `duration(3661, {compact: true})` → "1h 1m"
- `duration(3661, {max_units: 1})` → "1 hour"
- `duration(45)` → "45 seconds"
- `duration(0)` → "0 seconds"

---

### parse_duration(string) → number | error

將人工編寫的持續時間字串解析為秒數。

**接受的格式：**
- 緊湊格式："2h30m"、"2h 30m"、"2h, 30m"
- 詳細格式："2 hours 30 minutes"、"2 hours and 30 minutes"
- 小數："2.5 hours"、"1.5h"
- 單一單位："90 minutes"、"90m"、"90min"
- 冒號表示法："2:30"（解釋為 h:mm）、"2:30:00"（h:mm:ss）

**單位別名：**
- 秒：s、sec、secs、second、seconds
- 分鐘：m、min、mins、minute、minutes
- 小時：h、hr、hrs、hour、hours
- 天：d、day、days
- 週：w、wk、wks、week、weeks

**錯誤條件：**
- 空字串
- 沒有可解析的單位
- 負值

**理由：** 在接受的內容上要寬鬆。使用者以多種方式輸入持續時間。

---

### human_date(timestamp, reference?) → string

回傳上下文相關的日期字串。

**參數：**
- `timestamp`：要格式化的日期
- `reference`：用於比較的「當前」日期

**行為：**

| 條件 | 輸出 |
|-----------|--------|
| 同一天 | "Today" |
| 前一天 | "Yesterday" |
| 後一天 | "Tomorrow" |
| 過去 7 天內 | "Last {weekday}" |
| 未來 7 天內 | "This {weekday}" |
| 同一年 | "{Month} {day}" |
| 不同年 | "{Month} {day}, {year}" |

---

### date_range(start, end) → string

使用智慧縮寫格式化日期範圍。

**參數：**
- `start`：開始時間戳
- `end`：結束時間戳

**行為：**
- 同一天："March 5, 2024"
- 同一月："March 5–7, 2024"
- 同一年："March 5 – April 7, 2024"
- 不同年："December 28, 2024 – January 3, 2025"

**邊界案例：**
- `start` 等於 `end`：視為單日
- `start` 晚於 `end`：靜默交換

---

## 測試

### 測試資料格式

測試在 `tests.yaml` 中定義為語言無關的輸入/輸出對。

結構：
```yaml
function_name:
  - name: "人性化的測試名稱"
    input: { ... }        # 函數參數
    output: "expected"    # 預期回傳值
    error: true           # 僅當函數應出錯時存在
```

### 使用 tests.yaml

實作必須通過所有 tests.yaml 測試案例。工作流程：

1. **在目標語言中解析 tests.yaml**
2. **生成或編寫測試案例**：
   - 使用 `input` 參數呼叫函數
   - 斷言回傳值等於 `output`
   - 如果 `error: true`，斷言函數引發/回傳錯誤
3. **執行測試**並迭代直到全部通過

### 輸入欄位映射

每個函數都有特定的輸入欄位：

**timeago：**
```yaml
input: { timestamp: <number>, reference: <number> }
```

**duration：**
```yaml
input: { seconds: <number>, options?: { compact?: bool, max_units?: int } }
```

**parse_duration：**
```yaml
input: "<string>"  # 直接字串輸入，不是物件
```

**human_date：**
```yaml
input: { timestamp: <number>, reference: <number> }
```

**date_range：**
```yaml
input: { start: <number>, end: <number> }
```

### 測試生成範例

給定此 tests.yaml 條目：
```yaml
timeago:
  - name: "2 minutes ago - 90 seconds"
    input: { timestamp: 1704067110, reference: 1704067200 }
    output: "2 minutes ago"
```

生成（Python）：
```python
def test_timeago_2_minutes_ago_90_seconds():
    result = timeago(1704067110, reference=1704067200)
    assert result == "2 minutes ago"
```

生成（TypeScript）：
```typescript
test('timeago: 2 minutes ago - 90 seconds', () => {
  expect(timeago(1704067110, 1704067200)).toBe('2 minutes ago');
});
```

生成（Rust）：
```rust
#[test]
fn test_timeago_2_minutes_ago_90_seconds() {
    assert_eq!(timeago(1704067110, 1704067200), "2 minutes ago");
}
```

### 錯誤測試處理

對於帶有 `error: true` 的條目：

```yaml
parse_duration:
  - name: "error - empty string"
    input: ""
    error: true
```

生成（Python）：
```python
def test_parse_duration_error_empty_string():
    with pytest.raises(ValueError):
        parse_duration("")
```

生成（TypeScript）：
```typescript
test('parse_duration: error - empty string', () => {
  expect(() => parse_duration("")).toThrow();
});
```

### 額外測試

實作可以包含 tests.yaml 之外的額外測試，但是：
- 所有 tests.yaml 測試必須原封不動地通過
- 額外測試不得與規範行為矛盾
- tests.yaml 未涵蓋的邊界案例由實作定義

---

## 生成的文件

實作必須包含 `usage.md` 檔案，記錄如何在目標語言中使用函式庫。

### usage.md 要求

檔案應簡潔實用。包括：

1. **安裝** — 如何將函式庫新增到專案（匯入路徑、套件名稱等）

2. **快速入門** — 顯示每個函數基本用法的最小程式碼範例

3. **函數參考** — 對於每個函數：
   - 目標語言語法中的簽章
   - 參數類型和描述
   - 回傳類型
   - 一兩個範例

4. **錯誤處理** — 如何報告錯誤以及如何以慣用方式處理它們

5. **類型轉換** — 函式庫除了 Unix 時間戳之外接受哪些日期時間類型

### usage.md 範本

```markdown
# whenwords for [語言]

人性化的時間格式化和解析。

## 安裝

[如何匯入/require/新增函式庫]

## 快速入門

[顯示典型用法的 5-10 行範例]

## 函數

### timeago(timestamp, reference?) → string

[簽章、參數、範例]

### duration(seconds, options?) → string

[簽章、參數、範例]

### parse_duration(string) → number

[簽章、參數、範例]

### human_date(timestamp, reference?) → string

[簽章、參數、範例]

### date_range(start, end) → string

[簽章、參數、範例]

## 錯誤處理

[特定語言的錯誤處理模式]

## 接受的類型

[每個函數接受哪些類型]
```

保持在 150 行以內。開發人員應該能夠在一分鐘內瀏覽完畢。

---

## 實作檢查清單

在認為實作完成之前：

- [ ] 實作所有五個函數
- [ ] 通過所有 tests.yaml 測試
- [ ] 函數接受語言原生日期時間類型（不僅僅是 Unix 時間戳）
- [ ] 以慣用方式引發/回傳錯誤
- [ ] 單複數正確（"1 minute" vs "2 minutes"）
- [ ] 未來時間回傳 "in X" 而不是 "X ago"
- [ ] 零持續時間回傳 "0 seconds"
- [ ] 程式碼符合目標語言的慣用風格
- [ ] 生成包含函數簽章和範例的 usage.md

---

## 版本歷史

- **v0.1.0** - 初始規範
