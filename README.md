# DC_KOS_INIT_FLAGS

Dreamcast（KallistiOS）で `KOS_INIT_FLAGS()` マクロの使い方を確認するためのサンプルです。

## KOS_INIT_FLAGS とは

`KOS_INIT_FLAGS()` は、`main()` が呼ばれる前に KOS がどのサブシステムを初期化するか、
また実行ファイルにどのドライバをリンクするかを指定するマクロです。
指定しない場合は `KOS_INIT_FLAGS(INIT_DEFAULT)` と同じ扱いになります。

```c
INIT_DEFAULT = INIT_IRQ | INIT_FS_ALL | INIT_MAPLE_ALL | INIT_CDROM
```

必要なものだけを指定すると、使わないドライバがリンクされなくなり、実行ファイルも小さくなります。

## このサンプルで指定しているフラグ

```c
#define MY_INIT_FLAGS (INIT_IRQ | INIT_CONTROLLER | INIT_VMU | \
                       INIT_FS_RAMDISK | INIT_MALLOCSTATS)

KOS_INIT_FLAGS(MY_INIT_FLAGS);
```

| フラグ | 内容 |
| --- | --- |
| `INIT_IRQ` | 割り込みを有効化（ほぼ必須） |
| `INIT_CONTROLLER` | コントローラ用 maple ドライバ |
| `INIT_VMU` | VMU（ビジュアルメモリ）用 maple ドライバ |
| `INIT_FS_RAMDISK` | `/ram`（RAM ディスク）ファイルシステム |
| `INIT_MALLOCSTATS` | 終了直前に `malloc_stats()` を出力 |

`INIT_CDROM` / `INIT_NET` / `INIT_KEYBOARD` などは指定していないため、リンクされません。

## 画面の内容

- 各フラグの ON / off 一覧（有効なものは緑、無効なものは灰色）
- `/ram/test.txt` への書き込みと読み戻しの結果（`INIT_FS_RAMDISK` の動作確認）
- コントローラ / VMU の接続状態
- 押されているボタン（A / B / X / Y）とフレーム数

START ボタンを押すと終了し、`INIT_MALLOCSTATS` によって `malloc_stats()` の結果がコンソールに出力されます。

## 必要なもの

- [DreamSDK](https://www.dreamsdk.org/)（KallistiOS 開発環境、`C:\DreamSDK` にインストールされている想定）
- 実行用に [Flycast](https://github.com/flyinghead/flycast) などのエミュレータ（任意）

## ビルドと実行

Windows のコマンドプロンプト / PowerShell から `build.bat` を使います。
`build.bat` は DreamSDK の bash 上で `make` を実行し、引数をそのまま渡します。

```bat
build.bat          :: ビルド（init_flags.elf を生成）
build.bat run      :: Flycast で ELF を起動
build.bat clean    :: 生成物を削除
build.bat dist     :: strip したリリース用 ELF を作成
```

DreamSDK のシェル上で直接 `make` / `make run` を実行しても構いません。

Flycast のパスは既定で `/c/flycast/flycast.exe` です。別の場所にある場合は次のように指定します。

```sh
make run FLYCAST=/d/tools/flycast/flycast.exe
```

## ファイル構成

| ファイル | 内容 |
| --- | --- |
| `main.c` | サンプル本体 |
| `Makefile` | KOS 用 Makefile |
| `build.bat` | DreamSDK の bash で make を実行するバッチ |
