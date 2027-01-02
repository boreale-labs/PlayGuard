<!-- translated from docs/install.md, sha256 1b8e0e81129b -->
# 安裝

如何安裝、更新和移除 PlayGuard，以及它會在 SD 卡上寫入哪些檔案。安裝之後：[開始使用](getting-started.md)。返回 [README](../../README.md)。

## 取得方式

任選一種：

- **Homebrew App Store** / **sphaira 的 App Store**（同一個目錄）——搜尋 *PlayGuard* 並安裝即可。新版本會在審核後自動提供：通常比 GitHub 晚幾天。PlayGuard 知道自己是從那裡安裝的，會建議透過商店更新。
- **手動**——從[最新版本](https://github.com/boreale-labs/PlayGuard/releases/latest)下載 `playguard.zip`，解壓縮到 SD 卡的**根目錄**。應用程式會放在 `sd:/switch/boreale/playguard.nro`，它的檔案則在 `sd:/config/boreale/playguard/`。
- **Switch 2**（實驗性，kaiHEN） — 請改為下載 `playguard-switch2.zip`，解壓縮到 SD 卡根目錄。Homebrew App Store 中沒有。[可用功能](compatibility.md#nintendo-switch-2)。
- **sphaira › GitHub**——版本的 zip 檔已包含對應的項目（`/config/sphaira/github/playguard.json`）：第一次安裝之後，在 sphaira 中從 *GitHub* 更新即可。以其他方式安裝時（Homebrew App Store 不含這個項目），只要 SD 卡上有 sphaira，PlayGuard 就會在啟動時寫入它，這樣每個版本一上到 GitHub，sphaira 就會提供；*說明與關於 › 在 sphaira 的 GitHub 選單中顯示*（預設開啟）可以關閉它並移除該項目。

選用的**復原 sysmodule** 可以從 PlayGuard 安裝（*連線 › 元件*），也可以從它另外的下載檔（`playguard-rescue.zip`）手動安裝：同樣解壓縮到 SD 卡的根目錄，然後重新啟動主機。它會放在 `atmosphere/contents/4200000000505247/`，只有在 `RESCUE` 檔案要求時才會動作——請見[被鎖在外面？](troubleshooting.md#被鎖在外面)。

接著請**在遊戲之上**、用家長的使用者開啟 PlayGuard（[原因](compatibility.md#啟動器)）。

## 更新

- **在 PlayGuard 中：** *說明與關於 › 更新 › 更新方式*可以選擇更新的方式——在 PlayGuard 內（它會下載版本、檢查、取代自己並重新啟動）、sphaira、Homebrew App Store 或手動。開啟*每天檢查更新*時，有新版本時 PlayGuard 會開在新版本的畫面上。
- **復原 sysmodule** 有自己的版本號，只有模組變更時才會提升：PlayGuard 大多數更新都不會動到它。當*連線 › 元件*提供*更新*時（手動安裝：當該版本 `playguard-rescue.zip` 中的 `version.txt` 版本號高於卡上的時），裝上它並重新啟動主機。
- **遠端連線的代理程式**（若已安裝）：當 PlayGuard 附帶較新的版本時，會在下次啟動時提議更新（[Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed)，英文）。
- 設定、紀錄、設定檔和備份都會保留：它們在 `sd:/config/boreale/playguard/`，不在應用程式旁邊。

## 移除

刪除 `sd:/switch/boreale/playguard.nro`（應用程式），如果也要移除它的檔案，再刪除 `sd:/config/boreale/playguard/`；裝了選用的 sysmodule 的話，也要刪除 `sd:/atmosphere/contents/4200000000505247/`（復原）和 `sd:/atmosphere/contents/4200000000504741/`（代理程式），或先在*連線 › 元件*中移除它們。上限、PIN碼和限制都是主機本身的：它們**會留在主機上**。如果也要移除這些，請先使用*保護 › 刪除所有家長監護設定*。

## SD 卡上的檔案

全部都在 `sd:/config/boreale/playguard/`（應用程式本身留在 `sd:/switch/boreale/playguard.nro`：刪除或重新安裝應用程式都不會影響這些檔案）。舊版本把這些檔案放在應用程式旁邊，第一次啟動時已將它們移到這裡。

1.4.0 及更早版本中，應用程式位於 `sd:/switch/playguard/playguard.nro`，檔案位於 `sd:/config/playguard/`。首次啟動之後的版本時兩者都會被移動，不會遺失任何內容。接著請重新建立 PlayGuard 的捷徑和受保護的捷徑；如果使用復原模組，請重新列印復原頁面。退回 1.4.0 會從空白狀態開始。

- **`config.json`**——偏好設定（語言、主題、NTP 伺服器、*用PIN碼保護PlayGuard*……）；每個鍵的說明見 [config.md](../config.md)（英文）。無法讀取時，它會被保留為 `config.json.bad`（前一份保留為 `.bad.1`），設定會恢復為預設值；PlayGuard 會在啟動時提示一次
- **`profiles/`**——已儲存的遊玩時間上限設定檔
- **`full_backups/`**——完整備份（*備份 › 完整備份*），每份一個 `.zip`，以及還原前保留的最近三個狀態（`before_restore_…`）
- **`servers.json`**、**`lantern.json`**、**`lantern-leaving.json`**、**`backups.json`**、**`seen_messages.json`** — 僅在連線 *連線 › Lantern 伺服器* 後才有：伺服器的位址和名稱、此主機的存取權限、上次傳送加密備份的時間，以及（僅在你同意告知伺服器時）在伺服器沒有回應期間看過的訊息。你同意分享的內容在 **`sharing.json`** 中，在該伺服器上代表此主機的隨機編號在 `sd:/config/boreale/console_ids.json` 中。備份的金鑰在 `sd:/config/boreale/backup_key.json`，為此主機封存，並與其他 Boréale 自製軟體共用。它們絕不會出現在報告或備份中
- **`exports/`**——匯出的活動紀錄
- **`nand/<system>/`**——屬於某一個系統的資料，每個系統都有自己的家長監護：`sysmmc/` 是 sysMMC 的，`emummc/` 是 emuMMC 的。裡面有：`history.json`，變更紀錄（最新的 500 筆，包括遭主機拒絕的變更；無法讀取時會保留為 `history.json.bad`、前一份保留為 `.bad.1`，而不是直接覆蓋，PlayGuard 會提示一次；由較新的 PlayGuard 寫入的檔案（退回舊版之後）會保持原樣，PlayGuard 會在通知中說明）；`state.json`，*封鎖所有遊戲*、延長時間、待重新啟用的鎖定以及韌體選擇需要記住的內容（[config.md](../config.md#state-kept-between-launches)，英文）；`forwarders.json`，PlayGuard 建立的轉發器（無法讀取時會保留為 `forwarders.json.bad`，絕不覆寫；存在但無法讀取的檔案，包括 `link.conf`、`sync.conf`、`agent.conf` 或 Homebrew 選單的設定，會保持原樣並拒絕變更，而不是以預設值取代）；`watch.json`，PlayGuard 上次看到的主機狀態，用來判斷在它之外有哪些變更（[config.md](../config.md#watchjson)，英文；刪除它沒有影響）；`backups/`，設定的備份（絕不包含PIN碼）；`cache/`，最近一次讀取的遊玩活動（所有帳號，以及每個看過的帳號），下次啟動時會立即顯示，同時重新讀取記錄。這些資料夾出現之前的版本所留下的檔案，會歸到 PlayGuard 第一次啟動的那個系統
- **`cache/`**——遊戲圖示（`icons/`，最多 16 MB，主機語言變更時會清空），所有系統共用，這樣每次啟動時就不必重新讀取每款遊戲的名稱和圖示；Atmosphère、hekate、sys-patch 和韌體的版本說明（`sys_notes.json`，供*主機*使用）以及 PlayGuard 自己的版本說明（供*說明與關於*使用）；在開發者模式下，還有*安裝其他建置*的清單（`dev_builds.json`）
- **`sd:/config/boreale/github.json`**——*傳送報告…*，以及開發者模式下*安裝其他建置*所使用的 GitHub 登入資訊，已針對這台主機加密封存（SD 卡的副本在另一台主機上打不開任何東西）；登出時會刪除（*說明與關於 › 說明與診斷 › GitHub 帳戶*，登入後才會顯示）；主機上的所有 Boréale 應用程式共用一次登入，在其中一個登出即全部登出
- **`gate.nro`**、**`gate-<hash>.nro`**、**`gate_*.txt`**——受保護轉發器的關卡（*保護 › 受保護的自製軟體*）：它的程式、不需PIN碼的時段、禁止使用的時段和被拒後的暫停、在 PlayGuard 讀取之前記下的嘗試，以及啟動畫面持續多久（`gate_wait.txt`，每次啟動時讀取）
- **`previous_build.json`**、**`boot_check.json`**——直接在原處安裝建置之後：被取代的建置名稱（以 `playguard.nro.previous` 保留在 `.nro` 旁邊），以及下次啟動時的檢查（第一個畫面出現後即刪除）
- **`rescue_report.txt`**——復原 sysmodule 執行動作後留下的報告，直到 PlayGuard 在啟動時顯示它為止（無法讀取的報告會被刪除，PlayGuard 也會提示）
- **`rescue_nonce`**——一個隨機的驗證值，復原 sysmodule 會在報告中回應它，讓 PlayGuard 能分辨報告是 sysmodule 寫的還是手動寫的（[sysmodule/rescue/README.md](../../sysmodule/rescue/README.md)，英文）；每次啟動都會產生新的
- **`sync.conf`**——只有在設定過*Home Assistant*之後才會有：連線自己的設定（broker 的設定，包括密碼，位於 `sd:/config/boreale/link.conf`，與其他 Boréale 自製軟體共用）；兩者都絕不會出現在報告或上傳的內容中
- **`sync/`**——只在使用*Home Assistant*時才會有：已儲存的設定檔，供選用的代理程式使用（`profiles.txt`）；它為某一個系統讀取和寫入的內容，位於該系統的 `nand/<system>/sync/` 中（記錄、遊戲名稱、它所做的變更、它的事件）。sysMMC 和 emuMMC 共用 `sync.conf`，但在 Home Assistant 中是兩個裝置
- **`logs/`**——`reports/`，已儲存的診斷報告（絕不包含PIN碼或序號）；`crashes/`，每次當機一個檔案（讓 PlayGuard 停止的原因）；`uploads/`，每份線上傳送的報告各一個網際網路捷徑（`.url`）；`play_timer/`，開發者工具的遊玩時間記錄檔。要保留多少報告、當機檔案和連結：*說明與關於 › 日誌與報告*（依數量、天數或大小；最新的一份一定會保留）

更多細節請見 [packaging/README.md](../../packaging/README.md)（英文）。
