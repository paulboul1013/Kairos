# whenwords：一個沒有程式碼的開源函式庫

今天我發布了 [`whenwords`](https://github.com/dbreunig/whenwords)，一個相對時間格式化函式庫，它_不包含任何程式碼_。

`whenwords` 提供以下函數：

- **timeago** — 將時間戳轉換為相對時間字串，例如「3 小時前」或「2 天後」，基於參考時間。
- **duration** — 將秒數格式化為人類可讀的時長，例如「2 小時 30 分鐘」或緊湊模式的「2h 30m」。
- **parse_duration** — duration 的反向操作——將「2h 30m」或「2 小時 30 分鐘」等字串解析為秒數。
- **human_date** — 根據日期距離參考點的遠近，返回上下文日期字串，例如「今天」、「昨天」、「上週二」或「3 月 5 日」。
- **date_range** — 將起始和結束時間戳格式化為智能日期範圍，省略冗餘資訊：「2024 年 3 月 5-7 日」而不是「2024 年 3 月 5 日 – 2024 年 3 月 7 日」。

有_許多_函式庫執行類似的功能。但它們都不是語言無關的。

`whenwords` 支援 Ruby、Python、Rust、Elixir、Swift、PHP 和 Bash。我確信它也能在其他語言中運作。[這些只是我已經嘗試和測試過的語言](https://github.com/dbreunig/whenwords-examples)。

（我甚至將它實作為 Excel 公式。雖然那個版本需要一些工作來安裝。）

但就像我說的：`whenwords` 函式庫_不包含程式碼_。相反地，`whenwords` 包含規格和測試，具體來說：

- **SPEC.md**：詳細描述函式庫應該如何運作以及如何實作。
- **tests.yaml**：語言無關的測試案例清單，定義為輸入/輸出對，任何實作都必須通過。
- **INSTALL.md**：為你（人類）提供的 `whenwords` 建構說明。

安裝說明簡單得可笑，只是一個提示詞，貼到 Claude、Codex、Cursor 或其他工具中即可。它短到可以在這裡完整列印出來：

``` markdown
在 [語言] 中實作 whenwords 函式庫。

1. 閱讀 SPEC.md 以獲取完整的行為規格
2. 解析 tests.yaml 並生成測試檔案
3. 實作全部五個函數：timeago、duration、parse_duration、
   human_date、date_range
4. 執行測試直到全部通過
5. 將實作放置在 [位置]

所有 tests.yaml 測試案例都必須通過。請參閱 SPEC.md 的「測試」
章節以獲取測試生成範例。
```

選擇你的語言，選擇你的位置，複製、貼上，開始。

[我在這裡寫過關於 `whenwords` 的文章](https://www.dbreunig.com/2026/01/08/a-software-library-with-no-code.html)。
