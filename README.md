# C言語の壁を越えよう！
## ～メモリの世界から理解するC言語～

このリポジトリは、YouTubeチャンネル **CodeBoost Labo** の

**「C言語の壁を越えよう！ ～メモリの世界から理解するC言語～」**

シリーズで使用しているサンプルコードを公開しています。

動画を見ながら実際にコードを動かし、
メモリの動きを確認しながら学習できる内容になっています。

---

## YouTube


📺 [CodeBoost Labo](https://www.youtube.com/@CodeBoostLabo)


**[「C言語の壁を越えよう！ ～メモリの世界から理解するC言語～」](https://www.youtube.com/watch?v=vXqfDO7bKtU&list=PLSStSwK3lbKXaxudKh_MMLw3cBzE1nJuf)**


## サンプルコードと資料について

各フォルダには、動画で使用したサンプルコードと、動画の内容を教科書形式でまとめた資料（README.md）を収録しています。

動画だけでは見返しにくい内容も、文章とコードで復習できるようになっています。
ぜひ動画とあわせてご活用ください。

---

## 目次

| No | テーマ | サンプルコードと資料 |
|----|------|----------------|
| #0 | MacでC言語の開発環境を作ろう | [00_HelloWorld](samples/00_HelloWorld/) |
| #1 | メモリの中はどうなっている？ メモリダンプ関数を作ろう | [01_memory_dump](samples/01_memory_dump/) |
| #2 | コンピュータのメモリって何？ | [02_memory](samples/02_memory/) |
| #3 | 変数はメモリにどう保存される？<br>char・short・int・longをダンプしてみよう | [03_endian](samples/03_endian/) |
| #4 | メモリの順番が逆！？ エンディアンとは何か | [04_endian](samples/04_endian/) |
| #5 | 配列はメモリ上でどう並ぶ？ | [05_array_memory](samples/05_array_memory) |
| #6 | C言語最大の壁「ポインタ」まずは正体を知ろう| [06_pointer_basic](samples/06_pointer_basic) |
| #7 | ポインタ演算とは？なぜ「+1」で4バイト進むのか| [07_pointer_arithmetic](samples/07_pointer_arithmetic) |
| #8 | 配列とポインタは同じ？実は「似ているけど違う」| [08_array_pointer](samples/08_array_pointer) |
| #9 | 構造体とは何か？ 関連するデータを一つにまとめよう| [09_struct](samples/09_struct)|
| #10 | 構造体はメモリ上でどう並ぶ？ ～sizeofが予想より大きい理由～| [10_struct_memory](samples/10_struct_memory)|
| #11 | パディングを減らす方法とは？～メンバーの並び順でサイズが変わる！～| [11_struct_padding](samples/11_struct_padding)|
| #12 | 構造体ポインタと ->とは？メモリから理解するアロー演算子| [12_struct_pointer](samples/12_struct_pointer)|
| #13 | 文字列の最後には何がある？「\0」をメモリで確認| [13_string_memory](samples/13_string_memory)|
| #14 | char配列とcharポインタ）| [14_char_array_pointer](samples/14_char_array_pointer)|
| #15 | プログラムのメモリ構造| [15_memory_layout](samples/15_memory_layout)|
| #16 | スタックとヒープの違いとは？メモリの寿命で理解する| [16_stack_heap](samples/16_stack_heap)|
| #17 | [mallocで配列を確保！初期化はどうする？](https://youtu.be/sdjV4kH4nL8)| [17_malloc](samples/17_malloc)|
| #18 | [freeとは？メモリ解放のしくみと注意点](https://youtu.be/J8fF-cfFlhE)| [18_free](samples/18_free)|
| #19 | [ダングリングポインタとは？](https://youtu.be/gPHBpsI33GQ) | [19_dangling_pointer](samples/19_dangling_pointer) |
| #20 | [関数呼び出しとスタック〜引数とローカル変数はどう管理される？〜](https://youtu.be/6Hf3YCJ_YWw) | [20_function_stack](samples/20_function_stack) |
| #21 | [関数で変数を書き換えるには？swap関数で理解するポインタ引数](https://youtu.be/aoIXGieVP8Q) | [21_pointer_arg](samples/21_pointer_arg) |




---

## 共通ファイル

複数のサンプルで使用する共通ファイルです。

| ファイル | 説明 |
|----------|------|
| `samples/mdump.c` | メモリダンプ関数 |
| `samples/mdump.h` | `mdump` 関数のヘッダファイル |

---

## コンパイル方法

例えば、

`05_array_memory.c` をコンパイルする場合は、

```bash
clang samples/05_array_memory.c samples/mdump.c -o 05_array_memory
```

実行するには、

```bash
./05_array_memory
```

---

## 動作環境

このシリーズでは、以下の環境で動作を確認しています。

- macOS
- clang
- VS Code

---

## ライセンス

このリポジトリのサンプルコードは、
学習目的で自由にご利用いただけます。

動画や記事などで紹介していただける場合は、
YouTubeチャンネル **CodeBoost Labo** を紹介していただけると嬉しいです。

---

## CodeBoost Labo

CodeBoost Laboでは、

- C言語
- Ruby
- MySQL
- Docker
- AI駆動開発

など、

プログラミングやIT技術を楽しく学べるコンテンツを公開しています。

チャンネル登録もよろしくお願いします！
