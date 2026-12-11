/*
 * main.c  ―― プログラムの入り口(担当: A)
 *
 * やることは3つだけです。
 *   1. 乱数の種を決める(毎回ちがう展開にするため、今の時刻を使う)
 *   2. 画面の準備を view.c の view_init() に任せる(日本語の文字化けを防ぐ)
 *   3. ゲームの進行を phase.c の phase_run() に任せる
 *
 * ビルドと実行:
 *   gcc -Wall main.c phase.c battle.c job.c view.c input.c -o rpg -lxinput9_1_0
 *   ./rpg
 */
#include <stdlib.h>
#include <time.h>
#include "rpg.h"

int main(void)
{
    srand((unsigned int)time(NULL));
    view_init();
    phase_run();
    return 0;
}
