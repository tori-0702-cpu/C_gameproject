/*
 * C_main.c
 * プログラムの入り口。乱数の種を決めて、ゲームを始めるだけ。
 * 使い方: ./rpg      … 毎回ちがう乱数(時刻で決める)
 *         ./rpg 42   … 乱数の種を42に固定(テスト用。毎回同じ展開になる)
 * 担当: 担当C
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "A_common.h"
#include "C_game.h"

/*
 * main
 * 受け取るデータ: argc(引数の数)、argv(引数の文字列。argv[1] が乱数の種)
 * 返すデータ    : 0(正常終了)
 */
int main(int argc, char* argv[])
{
    Game game;  /* ゲーム全体のデータ。グローバル変数にはせず、ポインタで渡す */
    unsigned int seed;

    /* 乱数の種を決める。引数があればそれを使う */
    if (argc > 1) {
        seed = (unsigned int)strtoul(argv[1], NULL, INPUT_NUMBER_BASE);
    } else {
        seed = (unsigned int)time(NULL);
    }
    srand(seed);

    game_init(&game);
    game_run(&game);
    return 0;
}
