<!-- translated from docs/install.md, sha256 1b8e0e81129b -->
# 安装

如何安装、更新和删除 PlayGuard，以及它会在 SD 卡上写入哪些文件。安装之后：[快速上手](getting-started.md)。返回 [README](../../README.md)。

## 获取途径

任选其一：

- **Homebrew App Store** / **sphaira 的 App Store**（同一个目录）— 搜索 *PlayGuard* 并安装。新版本会自动获取，但要经过审核：通常比 GitHub 晚几天。PlayGuard 知道自己是从那里安装的，会推荐通过商店更新。
- **手动**— 从[最新版本](https://github.com/boreale-labs/PlayGuard/releases/latest)下载 `playguard.zip`，解压到 SD 卡的**根目录**。应用位于 `sd:/switch/boreale/playguard.nro`，它的文件位于 `sd:/config/boreale/playguard/`。
- **Switch 2**（实验性，kaiHEN） — 请改为下载 `playguard-switch2.zip`，解压到 SD 卡根目录。Homebrew App Store 中没有。[可用功能](compatibility.md#nintendo-switch-2)。
- **sphaira › GitHub** — 发布的 zip 已包含这个条目（`/config/sphaira/github/playguard.json`）：首次安装后，在 sphaira 的 *GitHub* 中更新。用其他方式安装时（Homebrew App Store 不带这个条目），如果 SD 卡上有 sphaira，PlayGuard 会在启动时写入它，这样新版本一发布到 GitHub，sphaira 就会提供；*帮助与关于 › 在 sphaira 的 GitHub 菜单中显示*（默认开启）可关闭此功能并移除该条目。

可选的**恢复 sysmodule** 可以从 PlayGuard 安装（*连接 › 组件*），也可以从它单独的下载（`playguard-rescue.zip`）手动安装：同样把它解压到 SD 卡的根目录，然后重启主机。它位于 `atmosphere/contents/4200000000505247/`，只有在 `RESCUE` 文件要求时才会起作用——见[被锁在外面？](troubleshooting.md#被锁在外面)。

然后**在游戏之上**、用家长的用户打开 PlayGuard（[原因](compatibility.md#启动器)）。

## 更新

- **在 PlayGuard 中：** *帮助与关于 › 更新 › 更新方式* 选择更新的方式——在 PlayGuard 内（它会下载发布版本、校验、替换自身并重新启动）、sphaira、Homebrew App Store 或手动。开启 *每天检查更新* 后，有新版本时 PlayGuard 打开时会显示它。
- **恢复 sysmodule** 有自己的版本号，只有模块变化时才会提升：PlayGuard 的大多数更新不会改动它。当 *连接 › 组件* 提供 *更新* 时（手动安装：当该版本 `playguard-rescue.zip` 中的 `version.txt` 版本号高于卡上的时），装上它并重启主机。
- **远程连接的代理程序**（如果已安装）：当 PlayGuard 附带了更新的版本时，会在下次启动时提议更新（[Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed)，英文）。
- 设置、历史记录、配置和备份都会保留：它们位于 `sd:/config/boreale/playguard/`，而不是应用旁边。

## 删除

删除 `sd:/switch/boreale/playguard.nro`（应用本身）；如果要连它的文件一起删除，再删除 `sd:/config/boreale/playguard/`；装了可选的 sysmodule 的话，还要删除 `sd:/atmosphere/contents/4200000000505247/`（恢复）和 `sd:/atmosphere/contents/4200000000504741/`（代理程序），或者先在 *连接 › 组件* 中移除它们。时间限制、PIN 和各项限制都是主机自身的：它们**会留在主机上**。如果也要删除它们，请先使用 *保护 › 删除所有家长控制*。

## SD 卡上的文件

全部位于 `sd:/config/boreale/playguard/`（应用本身留在 `sd:/switch/boreale/playguard.nro`：删除或重新安装应用不会影响这些文件）。早期版本把它们放在应用旁边，这些版本首次启动时已把它们移到这里。

1.4.0 及更早版本中，应用位于 `sd:/switch/playguard/playguard.nro`，文件位于 `sd:/config/playguard/`。首次启动之后的版本时两者都会被移动，不会丢失任何内容。然后请重新创建 PlayGuard 的快捷方式和受保护的快捷方式；如果使用恢复模块，请重新打印恢复页面。退回 1.4.0 会从空白状态开始。

- **`config.json`** — 偏好设置（语言、主题、NTP 服务器、*用PIN保护PlayGuard* 等）；所有键见 [config.md](../config.md)（英文）。如果无法读取，它会被保留为 `config.json.bad`（之前的一份保留为 `.bad.1`），设置恢复为默认值；PlayGuard 会在启动时提示一次
- **`profiles/`** — 已保存的游戏时间限制配置
- **`full_backups/`** — 完整备份（*备份 › 完整备份*），每份一个 `.zip`，以及恢复前保留的最近三个状态（`before_restore_…`）
- **`servers.json`**、**`lantern.json`**、**`lantern-leaving.json`**、**`backups.json`**、**`seen_messages.json`** — 仅在连接 *连接 › Lantern 服务器* 后才有：服务器的地址和名称、此主机的访问权限、上次发送加密备份的时间，以及（仅在你同意告知服务器时）在服务器没有响应期间看过的消息。你同意共享的内容在 **`sharing.json`** 中，在该服务器上代表此主机的随机编号在 `sd:/config/boreale/console_ids.json` 中。备份的密钥在 `sd:/config/boreale/backup_key.json`，为此主机封存，并与其他 Boréale 自制软件共用。它们绝不会出现在报告或备份中
- **`exports/`** — 游玩记录的导出文件
- **`nand/<system>/`** — 属于某一个系统的文件，每个系统都有自己的家长控制：`sysmmc/` 对应 sysMMC，`emummc/` 对应 emuMMC。其中：`history.json` 是更改历史（最近 500 条，包括主机拒绝的更改；无法读取时会保留为 `history.json.bad`，之前的一份保留为 `.bad.1`，而不是被覆盖，PlayGuard 会提示一次；回退版本后，由较新版本的 PlayGuard 写入的文件会保持原样，PlayGuard 会在通知中说明）；`state.json` 记录 *阻止所有游戏*、加时、待重新启用的锁定和系统版本选择需要记住的内容（[config.md](../config.md#state-kept-between-launches)，英文）；`forwarders.json` 是 PlayGuard 创建的转发器（无法读取时保留为 `forwarders.json.bad`，绝不覆盖；存在但读不出来的文件，包括 `link.conf`、`sync.conf`、`agent.conf` 或 Homebrew 菜单的配置，会保持原样，更改会被拒绝，而不是用默认值替换）；`watch.json` 记录 PlayGuard 上次看到的主机状态，用来发现在它之外发生的更改（[config.md](../config.md#watchjson)，英文；删除它没有影响）；`backups/` 是设置备份（从不包含 PIN）；`cache/` 是最近读取的游玩记录（所有用户，以及查看过的每个用户），下次启动时立即显示，同时重新读取记录。这些文件夹出现之前的版本留下的文件，会归入 PlayGuard 首次启动的那个系统
- **`cache/`** — 游戏图标（`icons/`，最多 16 MB，主机语言更改时清空），所有系统共用，这样每次启动时不必重新读取每个游戏的名称和图标；Atmosphère、hekate、sys-patch 和系统版本的版本说明（`sys_notes.json`，用于 *主机*），以及 PlayGuard 自己的版本说明（用于 *帮助与关于*）；在开发者模式下，还有 *安装其他构建* 的列表（`dev_builds.json`）
- **`sd:/config/boreale/github.json`** — *发送报告…* 以及开发者模式下 *安装其他构建* 所用的 GitHub 登录，针对本主机加密封存（把 SD 卡复制到另一台主机上什么也打不开）；退出登录即删除（*帮助与关于 › 帮助与诊断 › GitHub 账户*，登录后显示）；主机上的所有 Boréale 应用共用一次登录，在其中一个退出登录即在全部退出
- **`gate.nro`**、**`gate-<hash>.nro`**、**`gate_*.txt`** — 受保护转发器的门禁（*保护 › 受保护的自制软件*）：它的程序、免 PIN 时段、禁止使用的时段和被拒后的暂停、在 PlayGuard 读取之前记下的尝试，以及启动画面持续多久（`gate_wait.txt`，每次启动时读取）
- **`previous_build.json`**、**`boot_check.json`** — 原地安装构建之后：被替换的构建名称（它本身作为 `playguard.nro.previous` 保留在 `.nro` 旁边），以及下次启动时的检查（第一个画面出现后删除）
- **`rescue_report.txt`** — 恢复 sysmodule 执行操作后留下，直到 PlayGuard 在启动时显示它（无法读取的会被删除，PlayGuard 会提示）
- **`rescue_nonce`** — 一个随机挑战值，恢复 sysmodule 会在报告中回应它，这样 PlayGuard 能区分它写的报告和手写的报告（[sysmodule/rescue/README.md](../../sysmodule/rescue/README.md)，英文）；每次启动都会生成新的
- **`sync.conf`** — 只有在设置过 *Home Assistant* 之后才有：连接自身的设置（broker 的设置，包括密码，在 `sd:/config/boreale/link.conf` 中，与其他 Boréale 自制软件共用）；两者都从不出现在报告或上传内容中
- **`sync/`** — 只在使用 *Home Assistant* 时才有：已保存的配置，供可选的代理程序使用（`profiles.txt`）；它为某一个系统读取和写入的内容位于该系统的 `nand/<system>/sync/` 中（记录、游戏名称、它所做的更改、它的事件）。sysMMC 和 emuMMC 共用 `sync.conf`，但在 Home Assistant 中是两个设备
- **`logs/`** — `reports/` 是已保存的诊断报告（从不包含 PIN 或序列号）；`crashes/` 每次崩溃一个文件（是什么让 PlayGuard 停止）；`uploads/` 每份在线发送的报告一个网络快捷方式（`.url`）；`play_timer/` 是开发者工具的游戏时间记录文件。保留多少份报告、崩溃文件和链接：*帮助与关于 › 日志与报告*（按数量、时间或大小；最新的一份始终保留）

更多内容见 [packaging/README.md](../../packaging/README.md)（英文）。
