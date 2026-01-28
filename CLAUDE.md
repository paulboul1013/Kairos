# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 專案概述

**whenwords** 是一個「幽靈函式庫」——一個與語言無關的時間格式化和解析函數規範。本倉庫在設計上不包含任何實作程式碼。相反地，它提供：

- **SPEC.md**：所有函數的完整行為規範
- **tests.yaml**：125 個語言無關的測試案例（YAML 格式）
- **INSTALL.md**：透過 AI 生成實作的說明

核心概念：AI 代理讀取規範並在任何語言（Python、Rust、TypeScript、Go 等）中生成通過所有測試的實作。

## 倉庫結構

```
Kairos/
├── SPEC.md          # 完整的函數行為規範
├── tests.yaml       # 125 個測試案例（輸入/輸出配對）
├── INSTALL.md       # 實作生成說明
├── introduce.md     # 專案介紹和理念
├── LICENSE          # 開源授權
└── .gitignore       # 排除 examples/ 和 .claude/ 目錄
```

## 定義的核心函數

本函式庫規範了五個用於時間/日期操作的純函數：

1. **timeago(timestamp, reference)** → "3 hours ago"、"in 2 days"
2. **duration(seconds, options)** → "2 hours, 30 minutes" 或 "2h 30m"
3. **parse_duration(string)** → 解析 "2h 30m" 為秒數
4. **human_date(timestamp, reference)** → "Today"、"Last Tuesday"、"March 5"
5. **date_range(start, end)** → "March 5–7, 2024"

所有函數都是純函數（無副作用，不存取系統時鐘）。參考時間始終明確傳遞。

## 實作工作流程

當被要求為特定語言實作 whenwords 時：

1. **完整閱讀 SPEC.md** - 理解閾值、邊界情況、錯誤處理
2. **解析 tests.yaml** - 載入所有 125 個測試案例
3. **生成測試檔案** - 在目標語言的測試框架中建立測試
4. **實作函數** - 按照規範編寫函式庫程式碼
5. **迭代直到所有測試通過** - 測試數量：
   - 36 個 timeago 測試
   - 26 個 duration 測試
   - 33 個 parse_duration 測試
   - 21 個 human_date 測試
   - 9 個 date_range 測試

## 關鍵規範細節

### 設計原則 (SPEC.md:9-20)
- 僅限純函數 - 無副作用、無 I/O、不存取系統時鐘
- 時間戳為 Unix 秒數（也接受 ISO 8601 字串和原生 datetime 類型）
- 所有字串均為 UTF-8
- 僅支援英文（v0.1）
- 確定性輸出

### 輸出要求 (SPEC.md:23-40)
生成最小可運作檔案：
- ✅ 函式庫原始碼檔案
- ✅ 測試檔案
- ✅ usage.md 文件

不要生成套件發佈腳手架：
- ❌ setup.py、包含發佈元數據的 pyproject.toml
- ❌ 包含 repository/keywords 欄位的 Cargo.toml
- ❌ 包含發佈配置的 package.json
- ❌ CI/CD 配置

### 時區處理 (SPEC.md:93-104)
- 相對函數（timeago、duration、parse_duration）：時區無關
- 日曆函數（human_date、date_range）：預設為 UTC
- 實作可以新增可選的時區參數，但必須在 UTC 下通過所有規範測試

### 測試格式 (SPEC.md:268-385)
```yaml
function_name:
  - name: "描述性測試名稱"
    input: { param1: value1, param2: value2 }
    output: "預期結果"

  - name: "錯誤案例"
    input: { ... }
    error: true  # 函數應引發/返回錯誤
```

## 常見任務

### 為新語言實作
```
在 [LANGUAGE] 中實作 whenwords 函式庫。

1. 閱讀 SPEC.md 以了解完整的行為規範
2. 解析 tests.yaml 並生成測試檔案
3. 實作所有五個函數：timeago、duration、parse_duration、
   human_date、date_range
4. 執行測試直到全部通過
5. 將實作放置於 [LOCATION]

所有 tests.yaml 測試案例必須通過。請參閱 SPEC.md「Testing」章節
以了解測試生成範例。
```

### 驗證實作
執行生成的測試套件。所有 125 個測試必須在不修改的情況下通過。

### 更新規範
如果修改 SPEC.md 或 tests.yaml：
- 在兩個檔案中更新版本號
- 確保測試案例反映規範變更
- 清楚記錄破壞性變更

## 重要限制

- **此倉庫中無程式碼**：實作存放在 examples/（已忽略）或外部倉庫中
- **規範是真理來源**：所有實作必須通過未修改的 tests.yaml
- **語言無關**：在規範中避免語言特定的假設
- **向後相容性**：對 v0.1.0 規範的變更應盡可能為增量式

## 測試理念

tests.yaml 中的 125 個測試案例涵蓋：
- 邊界條件（「1 minute ago」和「2 minutes ago」之間的閾值）
- 邊界案例（零持續時間、相同時間戳、交換的日期範圍）
- 未來與過去處理（「in 3 hours」與「3 hours ago」）
- 格式變化（緊湊與詳細、max_units 限制）
- 錯誤條件（負值、空字串、無法解析的輸入）

測試定義為純輸入/輸出配對，使其可在任何語言中執行。
