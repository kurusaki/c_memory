# 【C言語の壁を越えよう！】関数呼び出しとスタック〜引数とローカル変数はどう管理される？〜

〜メモリの世界から理解するC言語〜

シリーズ第20回。

YouTube：[関数呼び出しとスタック〜引数とローカル変数はどう管理される？〜](https://youtu.be/6Hf3YCJ_YWw)

## この回で学ぶこと

- 関数を呼び出す順序と、呼び出し元へ戻る順序
- スタックとスタックフレームの役割
- 引数の値が仮引数へ渡されるしくみ
- ローカル変数の寿命と、呼び出し元の処理の再開
- 戻り値と、処理を再開する場所の違い

## 関数が終わると、なぜ元の処理に戻れる？

関数を呼び出すと、呼び出し先で処理を行い、終了すると呼び出し元の続きへ戻ります。その間、呼び出し元のローカル変数も保持されます。

この動きを理解する手がかりが、スタックとスタックフレームです。まずは三つの関数を使って、処理の流れを確認しましょう。

## ファイル構成

```text
20_function_stack/
├── README.md
└── function_stack.c
```

標準ライブラリだけを使用します。`mdump.c`とのリンクは不要です。今回は出力で関数の処理順序を確認し、スタックの役割を概念図で説明します。

## サンプルプログラム全体

ファイル：`function_stack.c`

```c
#include <stdio.h>

int add(int a, int b)
{
    int sum = a + b;
    printf("add: a=%d, b=%d, sum=%d\n", a, b, sum);
    return sum;
}

int calculate(int x)
{
    int total = add(x, 5);
    printf("calculate: x=%d, total=%d\n", x, total);
    return total * 2;
}

int main(void)
{
    int input = 10;
    printf("main: before call, input=%d\n", input);
    int result = calculate(input);
    printf("main: after call, result=%d\n", result);
    return 0;
}
```

`main`から`calculate`を呼び、さらに`calculate`から`add`を呼びます。`add`が10と5を足し、`calculate`がその結果を2倍にして、`main`へ返します。

## コンパイルと実行

リポジトリのルートから移動：

```sh
cd samples/20_function_stack
```

コンパイル：

```sh
clang -std=c17 -O0 -Wall -Wextra -Wpedantic function_stack.c -o function_stack
```

実行：

```sh
./function_stack
```

`-O0`は最適化を抑えてコンパイルする指定です。ただし、すべての変数が必ずスタックに置かれることを保証する指定ではありません。

## 実行結果

macOSのclangで、上記のコンパイルオプションを使用して警告なしでコンパイルし、実行して確認した結果です。

```text
main: before call, input=10
add: a=10, b=5, sum=15
calculate: x=10, total=15
main: after call, result=30
```

`calculate`の出力より先に`add`の出力が現れます。`calculate`の`printf`は、`add`が戻ってきてから実行されるためです。

この出力で確認できるのは処理の順序と値です。実際のスタックフレームの配置やアドレスを測定した結果ではありません。

## 呼び出す順序と戻る順序

```mermaid
sequenceDiagram
    participant M as main
    participant C as calculate
    participant A as add
    M->>C: calculate(input) ／ 値10を渡す
    activate C
    C->>A: add(x, 5) ／ 値10と5を渡す
    activate A
    A-->>C: 15を返す
    deactivate A
    C-->>M: 30を返す
    deactivate C
```

呼び出しは`main → calculate → add`、戻る順序は`add → calculate → main`です。このように、最後に積んだものから先に取り出すしくみを「後入れ先出し」といいます。スタックは、この順序でデータを管理するしくみです。

図では、説明対象の三つの関数に絞っています。`printf`内部の呼び出しは省略しています。

## スタックフレームとは？

一般的な実装では、関数の呼び出しに必要な作業領域をスタックに用意します。この呼び出し一回分の領域を、**スタックフレーム（stack frame）** と呼びます。

スタックフレームには、ローカル変数の保存場所、退避したレジスタの値、呼び出し元へ戻るための情報などが置かれます。ただし、何をスタックに置くかは実行環境やコンパイラによって変わります。

次の図は、`add`で`sum`を計算した時点の概念図です。実際のメモリ配置やアドレスの大小、フレームの大きさを示すものではありません。変数がすべてスタックに置かれると断定する図でもありません。

```mermaid
flowchart TB
    A["add：実行中<br/>a = 10、b = 5、sum = 15"]
    C["calculate：addの終了を待つ<br/>x = 10<br/>totalへの初期値の代入はまだ完了していない"]
    M["main：calculateの終了を待つ<br/>input = 10<br/>resultへの初期値の代入はまだ完了していない"]
    A -->|戻り値15| C
    C -->|戻り値30| M
    style A fill:#dff4ff,stroke:#2384b5,color:#111111
    style C fill:#e8f5e9,stroke:#388e3c,color:#111111
    style M fill:#fff3df,stroke:#d68b21,color:#111111
```

`add`を実行している間も、呼び出し元の`calculate`や`main`のローカル変数の寿命は続いています。呼び出し先が終了すると、呼び出し元は必要な状態を使って処理を再開できます。

## 引数は値が渡される

`calculate(input)`では、`input`の値10が、`calculate`の仮引数`x`へ渡されます。C言語の引数の受け渡しは、**値渡し**です。

`input`と`x`は別々の変数です。`calculate`の中で`x`の値を変更しても、その変更だけで`main`の`input`の値が変わることはありません。

続く`add(x, 5)`では、`x`の値10が仮引数`a`へ、5が仮引数`b`へ渡されます。`a`と`b`を使って計算した15が、`sum`に保存されます。

## 戻り値と戻る場所は別のもの

**戻り値**は、呼び出し元に渡す計算結果などの値です。`add`の`return sum;`は15を返し、その値で`calculate`の`total`が初期化されます。

一方、**戻り先アドレス**は、呼び出し元のどの命令から処理を再開するかを示す情報です。「何を返すか」と「どこに戻るか」は別の役割です。

戻り先の情報をレジスタに保持するか、スタックへ保存するかなどの具体的な方法は、CPUや呼び出し規約によって異なります。

## 関数が終わるとローカル変数はどうなる？

このサンプルのローカル変数や仮引数は、自動記憶域期間を持つ変数です。`add`が終了すると、`a`、`b`、`sum`の寿命が終わります。返された値15は、呼び出し元の`total`で使えます。

続いて`calculate`が終了すると、`x`と`total`の寿命が終わり、返された値30が`main`の`result`に保存されます。

一般的なスタックの実装では、終了した呼び出しの領域は再利用できる状態になります。これは、その領域がゼロで消去されるという意味ではありません。以前のデータが残っているように見えても、寿命が終わった変数を読み書きしてはいけません。前回のダングリングポインタにもつながる点です。

なお、`static`を付けたローカル変数は寿命が異なります。ここではサンプルに登場する、`static`を付けていない変数を扱っています。

## 引数は必ずスタックに置かれる？

引数やローカル変数は、必ずしもすべてスタックに置かれるわけではありません。CPU内部の小さな作業場所である**レジスタ**を使う場合もあります。

例えば、Arm 64ビットの呼び出し規約では、このサンプルのように整数の引数が数個だけなら、通常レジスタで渡されます。引数の型や数などによっては、スタックも使われます。

最適化によって関数の処理が呼び出し元に組み込まれ、独立したスタックフレームが作られない場合もあります。

C言語の規格は、引数やローカル変数を「スタック」という名前の領域に配置することまでは定めていません。値渡しや変数の寿命というC言語のルールと、それを実現するスタックやレジスタのしくみを分けて理解しましょう。

## まとめ

- 関数を入れ子に呼ぶと、最後に呼ばれた関数から順に戻ります。
- スタックフレームは、一般的な実装における関数呼び出し一回分の作業領域です。
- 引数は値渡しで、呼び出し元の変数と仮引数は別の変数です。
- このサンプルの仮引数とローカル変数は、関数の終了とともに寿命が終わります。
- 実際のデータの配置には、スタックだけでなくレジスタも使われます。

## シリーズ一覧・関連回

- [シリーズ全体の目次](../../README.md)
- [第16回：スタックとヒープの違い](../16_stack_heap/)（動画公開済み）
- [第19回：ダングリングポインタとは？](../19_dangling_pointer/)（動画公開済み）
- 第20回：関数呼び出しとスタック（この教材。[公開動画](https://youtu.be/6Hf3YCJ_YWw)）

## 参考資料

- [C11規格草案 N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)：6.2.4 オブジェクトの寿命、6.5.2.2 関数呼び出し
- [Arm AAPCS64](https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst)：レジスタ、スタック、引数の受け渡し
- [Apple：Writing ARM64 code for Apple platforms](https://developer.apple.com/documentation/xcode/writing-arm64-code-for-apple-platforms)：Appleプラットフォームの呼び出し規約
