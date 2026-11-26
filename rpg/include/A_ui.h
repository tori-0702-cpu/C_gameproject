/*
 * A_ui.h
 * 画面表示とキーボード入力をまとめたクラス。
 * 入力は fgets と strtol で読む(scanf は使わない)。
 * 入力が終わったら(EOF)「入力が終了しました」と表示してプログラムを終了する。
 * 担当: 担当A
 */
#ifndef UI_H
#define UI_H

#include "A_character.h"

/*
 * ui_print_menu
 * 役割      : 選択肢を「1: ○○  2: ○○ …」と番号付きで1行に表示する
 * 受け取るデータ:
 *   items : 選択肢の文字列の配列
 *   count : 選択肢の個数
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void ui_print_menu(const char* items[], int count);

/*
 * ui_input_number
 * 役割      : min 以上 max 以下の整数を入力させる
 *             範囲外の数・文字・空行が入力されたら、もう一度入力させる
 * 受け取るデータ:
 *   min : 受け付ける最小の数
 *   max : 受け付ける最大の数
 * 返すデータ:
 *   入力された数(必ず min 以上 max 以下)
 * 担当      : 担当A
 */
int ui_input_number(int min, int max);

/*
 * ui_input_name
 * 役割      : 名前を1行入力させる。改行は取り除き、空なら再入力させる
 *             入りきらない分は切り捨てる(日本語の文字の途中では切らない)
 * 受け取るデータ:
 *   buf  : 結果を入れる配列(中身を書き換える)
 *   size : buf のサイズ(バイト数)
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void ui_input_name(char* buf, int size);

/*
 * ui_print_status
 * 役割      : キャラクターの名前・職業・HP・MP・状態異常・バフを1行で表示する
 *             例: 勇者アレン [勇者]  HP 80/100  MP 20/20  状態: 毒(残り3)
 * 受け取るデータ:
 *   c : 表示するキャラクター
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void ui_print_status(const Character* c);

/*
 * ui_print_line
 * 役割      : 区切り線を1行表示する(追加した表示の補助関数)
 * 受け取るデータ:
 *   なし
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void ui_print_line(void);

#endif /* UI_H */
