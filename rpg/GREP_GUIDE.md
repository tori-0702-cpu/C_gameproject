# grep ガイド(RPG戦闘ゲーム)

コードの中から「どこに何があるか」を探すためのメモ。
コマンドはすべて `rpg/` フォルダで実行する。

## まずファイルの地図

| ファイル | 担当 | 中身 |
|---|---|---|
| `include/A_common.h` | A | **全員が使う土台**。前半=数値(`#define`)、後半=列挙型(`enum`) |
| `A_character` | A | キャラクターの構造体 `Character`、ダメージ・回復 |
| `A_ui` | A | 画面表示と入力 |
| `A_battle` | A | 戦闘(ダメージ計算、行動メニュー、ターン進行) |
| `B_setting` | B | 職業ごとの初期ステータス ＋ 難易度による敵の補正 |
| `B_status` | B | 状態異常(毒・混乱) |
| `B_magic` | B | 魔法 |
| `B_item` | B | アイテム |
| `C_field` | C | フィールドの移動 ＋ 敵リストと敵の生成 ＋ イベント |
| `C_game` | C | ゲーム全体の構造体 `Game` と状態の切り替え |
| `C_main.c` | C | `main` 関数 |

`A_common.h` 以外は、`include/○○.h`(関数の説明)と `src/○○.c`(中身)がペアになっている。

### 関数名の先頭でファイルが決まる

| 先頭 | ファイル |
|---|---|
| `character_` | A_character |
| `ui_` | A_ui |
| `battle_` | A_battle |
| `job_` `difficulty_` | B_setting |
| `status_` | B_status |
| `magic_` | B_magic |
| `item_` | B_item |
| `field_` `enemy_` `event_` | C_field |
| `game_` | C_game |

---

## よく使うオプション

| オプション | 意味 |
|---|---|
| `-n` | 行番号を出す |
| `-r` | フォルダの中を全部探す |
| `-w` | 単語として一致するものだけ(`hp` で `max_hp` を拾わない) |
| `-l` | ファイル名だけ出す |
| `-c` | 一致した行の数だけ出す |
| `-i` | 大文字・小文字を区別しない |
| `-A 数` / `-B 数` | 見つけた行の後ろ / 前も数行出す |

---

## 目的別のコマンド

### 関数の「中身」がどこにあるか

```sh
grep -rn "^[A-Za-z].*\bfield_menu(" src C_main.c
```
→ `src/C_field.c:54:void field_menu(Game* g)`

行頭から書かれている(字下げされていない)ものが定義、という決まりを使っている。

### 関数の「説明」(引数・戻り値)を読む

```sh
grep -n -B12 "^void field_menu(" include/C_field.h
```
説明のコメントは関数の宣言のすぐ上にあるので、`-B` で上の行も出す。

### 関数をどこで呼んでいるか

```sh
grep -rnw "field_menu" src C_main.c
```
定義の行も出るので、それ以外が呼び出しの場所。

### あるファイルの関数一覧

```sh
grep -n "^[A-Za-z].*(.*);" include/C_field.h
```
全部のヘッダの関数の数を数えるときは:
```sh
grep -c "^[A-Za-z].*(.*);" include/*.h
```

### 数値(定数)の値と、使っている場所

```sh
grep -rnw "EVENT_TRAP_DAMAGE" include src
```
`A_common.h` の行で値が分かり、`src/` の行で使っている場所が分かる。

似た名前の定数をまとめて見る(例: 全職業の最大HP):
```sh
grep -n "#define .*_HP " include/A_common.h
```

### 数値の種類ごとの区切り(B-1〜B-10)

```sh
grep -n "===== B-" include/A_common.h
```
→ `B-4 魔法`、`B-9 フィールド・イベント` などの見出しと行番号が出る。

### まとめたファイルの区切り

統合したファイルは `====================` の見出しで区切ってある。
```sh
grep -n "====================" include/*.h src/*.c
```
→ 例: `src/C_field.c:111:/* ==================== 敵 ==================== */`

### 型(構造体・列挙型)の一覧

```sh
grep -n "} [A-Za-z]*;" include/*.h
```
→ `Character`(A_character.h)、`Game`(C_game.h)、`JobType` などの enum(A_common.h)。

enum の中身を見る(例: イベントの種類):
```sh
grep -n -B8 "} EventType;" include/A_common.h
```

### 構造体のメンバーをどこで書き換えているか

```sh
grep -rn "\->hp *=" src
```
`=` の前のスペースは `*`(0個以上)にしておくと、字下げがそろえてあっても拾える。

### 画面に出る文字から探す

```sh
grep -rn "金りんご" src
grep -rn "力尽きた" src
```
実行中に見た文から、その処理をしているコードにたどり着ける。

### 担当ごとのファイル

```sh
grep -rl "担当: 担当C" include src
```

### どのファイルが、どのヘッダを読み込んでいるか

```sh
grep -rn '#include "C_field.h"' src include
```
ヘッダを書き換えたとき、影響があるファイルを調べるのに使う。

### 書きかけの印を探す

```sh
grep -rn "TODO\|FIXME" include src C_main.c
```
`\|` は「または」。

---

## 注意

- 日本語(UTF-8)もそのまま探せる。
- `*` や `(` などの記号は、特別な意味を持つことがある。うまくいかないときは `grep -F "文字"` にすると、書いた文字をそのまま探す。
- `.o` ファイルにも一致することがあるので、探す場所は `src include C_main.c` にしておく。
