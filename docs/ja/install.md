<!-- translated from docs/install.md, sha256 1b8e0e81129b -->
# インストール

PlayGuard のインストール、アップデート、削除の方法と、PlayGuard が SD カードに書き込むファイルについて説明します。インストールしたら、[はじめに](getting-started.md)へ。トップページは [README](../../README.md)。

## 入手方法

次のどれかを選んでください。

- **Homebrew App Store** / **sphaira の App Store**（同じカタログ） — *PlayGuard* を検索してインストールしてください。新しいリリースは審査のあとに自動で取り込まれます（多くは GitHub の数日後です）。PlayGuard はそこからインストールされたことを認識し、ストアでのアップデートをおすすめします。
- **手動** — [最新リリース](https://github.com/boreale-labs/PlayGuard/releases/latest)から `playguard.zip` をダウンロードし、SD カードの**ルート**に展開します。アプリは `sd:/switch/boreale/playguard.nro` に、アプリのファイルは `sd:/config/boreale/playguard/` に入ります。
- **Switch 2**（実験的、kaiHEN） — 代わりに `playguard-switch2.zip` をダウンロードし、SD カードのルートに展開します。Homebrew App Store にはありません。[動作する機能](compatibility.md#nintendo-switch-2)。
- **sphaira › GitHub** — リリースの zip にはエントリー（`/config/sphaira/github/playguard.json`）が入っています。一度インストールしたあとは、sphaira の *GitHub* からアップデートできます。ほかの方法でインストールした場合（Homebrew App Store はこのエントリーを含めません）は、SD カードに sphaira があれば PlayGuard が起動時にエントリーを書き込むので、sphaira は GitHub に公開されしだい各リリースを提案します。*ヘルプと情報 › sphairaのGitHubメニューに登録*（初期設定はオン）をオフにすると、エントリーを削除します。

オプションの**リカバリー sysmodule** は、PlayGuard からインストールするか（*接続 › コンポーネント*）、専用のダウンロード（`playguard-rescue.zip`）から手動でインストールします。手動の場合は、これも SD カードのルートに展開し、本体を再起動してください。`atmosphere/contents/4200000000505247/` に入り、`RESCUE` ファイルで求められたときにだけ動きます。[ロックされて入れない？](troubleshooting.md#ロックされて入れない)を参照してください。

そのあと、PlayGuard を**ゲームの上から**、保護者のユーザーで開きます（[理由](compatibility.md#ランチャー)）。

## アップデート

- **PlayGuard で：** *ヘルプと情報 › アップデート › アップデート方法* で方法を選びます。PlayGuard 内で（リリースをダウンロードして確認し、自分を置き換えて再起動します）、sphaira、Homebrew App Store、手動のどれかです。*毎日アップデートを確認* がオンなら、新しいリリースがあるとき、PlayGuard はそのリリースの画面で開きます。
- **リカバリー sysmodule** には独自のバージョンがあり、モジュールが変わったときだけ上がります。PlayGuard のアップデートのほとんどはこれを変えません。*接続 › コンポーネント* に *更新* が出たら（手動の場合: リリースの `playguard-rescue.zip` にある `version.txt` の番号がカードのものより大きいとき）、入れ替えて本体を再起動してください。
- **リモート接続のエージェント** は、インストールしてあれば、PlayGuard がより新しいものを含むとき、次の起動時に提案されます（[Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed)、英語）。
- 設定、履歴、プリセット、バックアップはそのまま残ります。アプリの隣ではなく、`sd:/config/boreale/playguard/` にあるからです。

## 削除

`sd:/switch/boreale/playguard.nro`（アプリ）を削除します。アプリのファイルも消すなら `sd:/config/boreale/playguard/` も、オプションの sysmodule を入れていれば `sd:/atmosphere/contents/4200000000505247/`（リカバリー）と `sd:/atmosphere/contents/4200000000504741/`（エージェント）も削除します。先に *接続 › コンポーネント* で削除することもできます。上限、暗証番号、制限は本体自身のものなので、**本体に残ります**。それらも消すには、先に *保護 › みまもり設定をすべて削除* を使ってください。

## SD カード上のファイル

すべて `sd:/config/boreale/playguard/` にあります（アプリ自体は `sd:/switch/boreale/playguard.nro` にあるので、アプリを削除・再インストールしてもこれらのファイルは残ります）。これらのファイルをアプリと同じ場所に置いていた以前のバージョンでは、最初の起動時にここへ移動しました。

1.4.0 までは、アプリは `sd:/switch/playguard/playguard.nro`、ファイルは `sd:/config/playguard/` にありました。それより新しいバージョンを初めて起動すると両方が移動され、何も失われません。その後、PlayGuard のショートカットと保護付きショートカットを作り直し、復旧モジュールを使う場合はそのページをもう一度印刷してください。1.4.0 に戻すと空の状態で始まります。

- **`config.json`** — オプション（言語、テーマ、NTP サーバー、*PlayGuardを暗証番号で保護* …）。すべてのキーは [config.md](../config.md)（英語）にあります。読み込めないファイルは `config.json.bad` として残され（その前のものは `.bad.1`）、設定は初期値に戻ります。PlayGuard は起動時に一度そのことを知らせます
- **`profiles/`** — 保存したプレイ時間のプリセット
- **`full_backups/`** — 完全バックアップ（*バックアップ › 完全バックアップ*）。それぞれ1つの `.zip` です。復元前に保存した最新の3つの状態（`before_restore_…`）もここにあります
- **`backups.json`**、**`seen_messages.json`**、**`server_in_use.json`**、**`accesses.json`** — *接続 › Lantern サーバー* に接続したあとだけ：最後に暗号化バックアップを送った日時、サーバーに伝えることに同意した場合のみ、サーバーが応答しない間に見たメッセージ、PlayGuard がどのサーバーと通信するか、そして最後に確認したアクセス権。共有に同意した内容は **`sharing.json`** に、そのサーバーでこの本体を表すランダムな番号は `sd:/config/boreale/console_ids.json` にあります。バックアップの鍵は `sd:/config/boreale/backup_key.json` にあり、この本体用に封印され、ほかの Boréale の homebrew と共有します。どれもレポートやバックアップには決して入りません
- **`exports/`** — プレイ記録のエクスポート
- **`nand/<system>/`** — システムごとのデータです。システムはそれぞれ独自のみまもり設定を持っています。sysMMC は `sysmmc/`、emuMMC は `emummc/` です。中身は次のとおりです。`history.json`：変更履歴（新しいものから 500 件。本体が拒否した変更も含みます。読み込めないファイルは上書きせずに `history.json.bad`、その前のものは `.bad.1` として残し、PlayGuard が一度知らせます。ロールバックのあとに残る、より新しい PlayGuard が書いたファイルはそのままにして、PlayGuard がお知らせで伝えます）。`state.json`：*すべてのソフトをブロック*、延長、保留中の再ロック、ファームウェアの選択のために覚えておく内容（[config.md](../config.md#state-kept-between-launches)、英語）。`forwarders.json`：PlayGuard が作成したフォワーダー（読み込めないものは `forwarders.json.bad` として残し、上書きしません。`link.conf`、`sync.conf`、`agent.conf`、Homebrewメニューの設定を含め、あるのに読めないファイルはそのままにして、初期値に置き換えず変更を拒否します）。`watch.json`：PlayGuard が最後に見た本体の状態で、PlayGuard の外で変わったことを知らせるために使います（[config.md](../config.md#watchjson)、英語。削除しても問題ありません）。`backups/`：設定のバックアップ（暗証番号は含みません）。`cache/`：最後に読み込んだプレイ記録（すべてのユーザーと、表示した各ユーザー）。次の起動時、記録を読み直している間にすぐ表示されます。これらのフォルダーができる前のバージョンのファイルは、PlayGuard が最初に起動したシステムに移されます
- **`cache/`** — ゲームのアイコン（`icons/`、最大 16 MB、本体の言語が変わると空になります）。すべてのシステムで共有し、起動のたびに各ゲームから名前とアイコンを読み直さずに済むようにします。Atmosphère、hekate、sys-patch、ファームウェアのリリースノート（`sys_notes.json`、*本体* 用）と、PlayGuard 自身のリリースノート（*ヘルプと情報* 用）。開発者モードでは、*別のビルドをインストール* の一覧（`dev_builds.json`）
- **`sd:/config/boreale/servers.json`**、**`lantern.json`**、**`lantern-leaving.json`**、**`companions.json`** — Lantern サーバーの情報で、本体のすべての Boréale アプリで共通の 1 つのリストです。サーバーのアドレスと名前、各サーバーへのこの本体のアクセス権（この本体用に封印）、まだ返却していないアクセス権、サーバーが案内する内容が入ります。1 つのアプリで追加または削除したサーバーは、すべてのアプリに反映されます。これらを `sd:/config/boreale/playguard/` に置いていたバージョンのファイルは、最初の起動時に移されます
- **`sd:/config/boreale/github.json`** — *レポートを送信…* と、開発者モードでは *別のビルドをインストール* で使う GitHub のログイン情報です。この本体用に封をして保存します（SD カードをコピーしても、別の本体では何も開けません）。ログアウトすると削除されます（*ヘルプと情報 › ヘルプと診断 › GitHub アカウント*、ログイン中に表示されます）。サインインは本体のすべてのBoréaleアプリで共通で、どれか1つでログアウトするとすべてでログアウトします
- **`gate.nro`**、**`gate-<hash>.nro`**、**`gate_*.txt`** — 保護されたフォワーダーのゲート（*保護 › 保護したHomebrew*）です。そのプログラム、暗証番号なしの時間帯、利用不可の時間、拒否後の一時停止、PlayGuard が読み込むまでの試行の記録、起動画面の表示時間（`gate_wait.txt`。起動のたびに読み込まれます）
- **`previous_build.json`**、**`boot_check.json`** — ビルドをその場でインストールしたあとに使います。置き換えたビルドの名前（そのビルドは `.nro` の隣に `playguard.nro.previous` として残ります）と、次回の起動のチェック（最初の画面が表示されると削除されます）
- **`rescue_report.txt`** — リカバリー sysmodule が動作したあとに残すファイルです。PlayGuard が起動時に表示するまで残ります（PlayGuard が読み込めない場合は削除され、そのことを知らせます）
- **`rescue_nonce`** — リカバリー sysmodule がレポートの中で答えるランダムなチャレンジです。これで PlayGuard は、sysmodule が書いたレポートと手で書かれたレポートを見分けられます（[sysmodule/rescue/README.md](../../sysmodule/rescue/README.md)、英語）。起動のたびに新しくなります
- **`sync.conf`** — *Home Assistant* を設定したあとにだけ作られます。接続自体の設定です（ブローカーの設定はパスワードも含めて `sd:/config/boreale/link.conf` にあり、ほかの Boréale homebrew と共有します）。どちらもレポートやアップロードには決して含まれません
- **`sync/`** — *Home Assistant* を使うときだけ作られます。オプションのエージェント用に保存したプリセット（`profiles.txt`）。エージェントが 1 つのシステムについて読み書きするものは、そのシステムの `nand/<system>/sync/` にあります（記録、ゲーム名、変更した内容、イベント）。sysMMC と emuMMC は `sync.conf` を共有しますが、Home Assistant では 2 つのデバイスになります
- **`logs/`** — `reports/`：保存した診断レポート（暗証番号やシリアル番号は含みません）。`crashes/`：クラッシュごとに 1 ファイル（PlayGuard が止まった原因）。`uploads/`：オンラインで送信したレポートごとのインターネットショートカット（`.url`）。`play_timer/`：開発者ツールのプレイ時間記録ファイル。レポート、クラッシュファイル、リンクをいくつ残すかは *ヘルプと情報 › ログとレポート* で設定します（件数、日数、容量で指定。最新のものは必ず残ります）

詳しくは [packaging/README.md](../../packaging/README.md)（英語）をご覧ください。
