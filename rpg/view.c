/*
 * view.c  ―― 画面への表示と、キーボード・コントローラーからの入力(担当: A)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・printf と scanf を使ってよいのは、このファイルだけです。
 *   他のファイルは「何を表示したいか」を引数で渡し、表示はここに任せます。
 *   こうしておくと、画面の見た目を変えたいときに、このファイルだけ直せば済みます。
 * ・このファイルの関数は、受け取った値を表示するだけで、ゲームのデータを変えません。
 *   (引数の構造体はコピーなので、ここで書き換えても呼んだ側には影響しません)
 * ・%s は文字列、%d は整数を表示する書式です。%3d のように数字を入れると、
 *   3けた分の幅をとって右にそろえます。
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>  /* Sleep, SetConsoleOutputCP */
#include <xinput.h>   /* XInputGetState: コントローラーを読む Windows の関数 */
#include "rpg.h"

/* 今の入力のしかた。起動時はキーボードで、view_set_input_mode で切り替わる */
static InputMode input_mode = INPUT_MODE_KEYBOARD;

/* ソースは UTF-8 で書いてあるが、Windows のコンソールは最初 Shift_JIS(932)のことが多い。
 * そのままだと日本語が文字化けするので、画面の文字コードを UTF-8(65001)に合わせる */
void view_init(void)
{
    SetConsoleOutputCP(CP_UTF8);
}

void view_set_input_mode(InputMode mode)
{
    input_mode = mode;
}

/* XInputGetState は、つながっていれば ERROR_SUCCESS を返す。0 は1台目のコントローラー */
bool view_controller_connected(void)
{
    XINPUT_STATE state;
    return XInputGetState(0, &state) == ERROR_SUCCESS;
}

/*
 * ask_number_by_controller: コントローラーで min〜max の番号を選んでもらう
 * 受け取るもの: min 受け付ける最小の番号 / max 受け付ける最大の番号
 * 返すもの:     選ばれた番号(必ず min〜max の範囲)
 * 変えるもの:   コントローラーを読む(十字キーで番号を変え、A ボタンで決める)
 *
 * コントローラーは scanf のように「入力を待つ」ことができないので、
 * 16ミリ秒ごとにボタンの状態を読み、前回と比べて「今押された」ボタンだけを拾う。
 * こうしないと、押しっぱなしの間ずっと番号が変わり続けてしまう。
 */
static int ask_number_by_controller(int min, int max)
{
    XINPUT_STATE state;
    WORD         now;              /* 今押されているボタン(1ビットが1つのボタン) */
    WORD         prev = 0;         /* 前回押されていたボタン */
    WORD         pressed;          /* 今回新しく押されたボタン */
    int          number = min;
    bool         connected = true;

    /* 前の選択で押した A ボタンがまだ押されていても、すぐ決定しないようにする */
    if (XInputGetState(0, &state) == ERROR_SUCCESS) {
        prev = state.Gamepad.wButtons;
    }

    printf("(十字キーで選ぶ / A で決定)\n");
    printf("> [ %d ]", number);
    fflush(stdout);   /* 改行しない表示は、すぐ画面に出るように押し出す */

    while (true) {
        Sleep(16);
        if (XInputGetState(0, &state) != ERROR_SUCCESS) {
            if (connected) {
                printf("\nコントローラーが外れました。つなぎ直してください。\n");
                connected = false;
            }
            continue;
        }
        now = state.Gamepad.wButtons;
        if (!connected) {
            connected = true;
            prev = now;
            printf("> [ %d ]", number);
            fflush(stdout);
            continue;
        }
        pressed = now & ~prev;
        prev    = now;

        if (pressed & XINPUT_GAMEPAD_A) {
            printf("\n");
            return number;
        }
        if (pressed & (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_RIGHT)) {
            number = (number < max) ? number + 1 : min;
        } else if (pressed & (XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT)) {
            number = (number > min) ? number - 1 : max;
        } else {
            continue;
        }
        printf("\r> [ %d ]", number);   /* \r で行の先頭に戻って上書きする */
        fflush(stdout);
    }
}

/*
 * skip_rest_of_line: 入力の残り(Enter まで)を読み捨てる
 * 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   キーボード入力の残りを読み捨てる
 *
 * 「abc」のように数字でないものが入力されると、scanf はそれを読まずに残します。
 * 残ったままだと次の scanf も同じ所でつまずき、無限ループになるので、ここで捨てます。
 */
static void skip_rest_of_line(void)
{
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

/*
 * view_ask_number: min〜max の番号を入力してもらう
 * 受け取るもの: min 受け付ける最小の番号 / max 受け付ける最大の番号
 * 返すもの:     入力された番号(必ず min〜max の範囲)
 * 変えるもの:   キーボードから読む。入力が終わっていたらゲームを終了する
 *               (コントローラーに切り替えてあれば、コントローラーから読む)
 */
int view_ask_number(int min, int max)
{
    int number;
    int read_count;

    if (input_mode == INPUT_MODE_CONTROLLER) {
        return ask_number_by_controller(min, max);
    }

    while (true) {
        printf("> ");
        /*
         * scanf の & について: scanf は「number という箱の場所」を受け取って、
         * そこに読んだ値を書き込みます。& は「場所を渡す」という意味の記号です。
         * (これがポインタの入り口です。このゲームで使うのはここだけです)
         *
         * scanf の戻り値は「うまく読めた個数」です。
         *   1   … 数字が読めた
         *   0   … 数字ではないものが入力された
         *   EOF … 入力そのものが終わった(ファイルを流し込んだときなど)
         */
        read_count = scanf("%d", &number);

        if (read_count == EOF) {
            printf("\n入力が終わったので、ゲームを終了します。\n");
            exit(0);
        }
        skip_rest_of_line();

        if (read_count == 1 && number >= min && number <= max) {
            return number;
        }
        printf("%d 〜 %d の番号を入力してください。\n", min, max);
    }
}

void view_show_input_select(void)
{
    printf("操作方法を選んでください(キーボードで番号を入力)\n");
    printf("  1: キーボード\n");
    printf("  2: コントローラー\n");
}

void view_show_input_mode(InputMode mode)
{
    switch (mode) {
    case INPUT_MODE_KEYBOARD:
        printf("キーボードで操作します。\n");
        break;
    case INPUT_MODE_CONTROLLER:
        printf("コントローラー入力に切り替えました。ここからはコントローラーで操作します。\n");
        break;
    }
}

void view_show_controller_not_found(void)
{
    printf("コントローラーが見つかりません。つないでから、もう一度選んでください。\n");
}

void view_show_title(void)
{
    printf("\n");
    printf("========================================\n");
    printf("                  RPG\n");
    printf("   スライム、ゴブリン、魔王を倒せ!\n");
    printf("========================================\n");
    printf("職業を選んでください\n");
}

/* number: 画面の番号 / preview: その職業の勇者(ステータスを見せるため) */
void view_show_job_option(int number, Character preview)
{
    printf("  %d: %s  HP %2d  SP %2d  攻撃 %2d  防御 %2d\n",
           number, preview.name, preview.max_hp, preview.max_sp,
           preview.attack, preview.defense);
}

/* stage は 0 から数えるので、表示するときは +1 する */
void view_show_battle_start(int stage, Character enemy)
{
    printf("\n----- 第%d戦: %s があらわれた! -----\n", stage + 1, enemy.name);
}

void view_show_status(int turn, Character hero, Character enemy)
{
    printf("\n[ターン %d]\n", turn);
    printf("  %s [HP: %3d/%3d] [SP: %2d/%2d]\n",
           hero.name, hero.hp, hero.max_hp, hero.sp, hero.max_sp);
    printf("  %s [HP: %3d/%3d]\n", enemy.name, enemy.hp, enemy.max_hp);
}

void view_show_command_menu(int heals_left)
{
    printf("どうする? 1:攻撃 2:回復(あと%d回) 3:防御 4:スキル\n", heals_left);
}

/* hero_sp がスキルの消費SPより少ないときは「SPが足りない」と添える */
void view_show_skill_option(int number, Skill skill, int hero_sp)
{
    printf("  %d: %s (SP %d)", number, skill.name, skill.sp_cost);
    if (hero_sp < skill.sp_cost) {
        printf("  ※SPが足りない");
    }
    printf("\n");
}

/* critical が true なら「会心の一撃」と表示する */
void view_show_attack(Character attacker, Character target, int damage, bool critical)
{
    printf("%sの攻撃!", attacker.name);
    if (critical) {
        printf(" 会心の一撃!!");
    }
    printf(" %s に %d のダメージ!\n", target.name, damage);
    if (target.hp <= 0) {
        printf("%s はたおれた!\n", target.name);
    }
}

void view_show_heal(Character who, int amount)
{
    printf("%s のHPが %d 回復した! [HP: %d/%d]\n", who.name, amount, who.hp, who.max_hp);
}

void view_show_defend(Character who)
{
    printf("%s は身を守っている。\n", who.name);
}

void view_show_skill_use(Character who, Skill skill)
{
    printf("%s は %s を使った!\n", who.name, skill.name);
}

/* success が true なら逃げられた */
void view_show_escape(bool success)
{
    if (success) {
        printf("うまく逃げ出した!\n");
    } else {
        printf("しかし、逃げられなかった!\n");
    }
}

void view_show_no_heals_left(void)
{
    printf("この戦闘では、もう回復できない!\n");
}

void view_show_not_enough_sp(void)
{
    printf("SPが足りない!\n");
}

void view_show_battle_end(BattleResult result, Character enemy)
{
    switch (result.outcome) {
    case OUTCOME_WIN:
        printf("\n★ %s に勝利! (%dターン / 与えたダメージ %d)\n",
               enemy.name, result.turns, result.damage_dealt);
        break;
    case OUTCOME_LOSE:
        printf("\n%s に負けてしまった…\n", enemy.name);
        break;
    case OUTCOME_ESCAPE:
        printf("\n%s から逃げ出した。\n", enemy.name);
        break;
    }
}

void view_show_rest(Character hero)
{
    printf("ひと休みした。 %s [HP: %d/%d] [SP: %d/%d]\n",
           hero.name, hero.hp, hero.max_hp, hero.sp, hero.max_sp);
}

void view_show_ending(BattleOutcome last)
{
    printf("\n========================================\n");
    switch (last) {
    case OUTCOME_WIN:
        printf("  魔王をたおした! GAME CLEAR\n");
        break;
    case OUTCOME_LOSE:
        printf("  GAME OVER\n");
        break;
    case OUTCOME_ESCAPE:
        printf("  勇者は村へ逃げ帰った… GAME OVER\n");
        break;
    }
    printf("========================================\n");
}

void view_show_retry_menu(void)
{
    printf("もう一度遊びますか? 1:はい 2:いいえ\n");
}
