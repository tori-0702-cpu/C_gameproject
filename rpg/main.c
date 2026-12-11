/*
 * main.c  ―― プログラムの入り口(担当: A)
 *
 * やることは2つだけです。
 *   1. 乱数の種を決める(毎回ちがう展開にするため、今の時刻を使う)
 *   2. ゲームの進行を phase.c の phase_run() に任せる
 *
 * ビルドと実行:
 *   gcc -Wall main.c phase.c battle.c job.c view.c -o rpg -lxinput9_1_0
 *   ./rpg
 */
#include <stdlib.h>
#include <time.h>
#include "rpg.h"

int main(void)
{
    srand((unsigned int)time(NULL));
    phase_run();
    return 0;
}
