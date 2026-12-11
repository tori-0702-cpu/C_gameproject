/*
 * input.c  ―― キーボード・コントローラーからの入力(担当: A)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・scanf とコントローラーを読む Windows の関数を使ってよいのは、このファイルだけです。
 * ・入力を待っている間の案内(「> 」や「十字キーで選ぶ」など)は、入力の処理と
 *   切り離すと読みにくくなるので、ここで printf します。
 *   それ以外のゲーム画面の表示は view.c に任せます。
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>  /* Sleep */
#include <xinput.h>   /* XInputGetState: コントローラーを読む Windows の関数 */
#include "rpg.h"

/* 今の入力のしかた。起動時はキーボードで、input_set_mode で切り替わる */
static InputMode input_mode = INPUT_MODE_KEYBOARD;

void input_set_mode(InputMode mode)
{
    input_mode = mode;
}

/* XInputGetState は、つながっていれば ERROR_SUCCESS を返す。0 は1台目のコントローラー */
bool input_controller_connected(void)
{
    XINPUT_STATE state;
    return XInputGetState(0, &state) == ERROR_SUCCESS;
}

/* 決定ボタン。input_setup_confirm_button で決め直すまでは A ボタン */
static WORD confirm_button = XINPUT_GAMEPAD_A;

/* 前回読んだときに押されていたボタン(1ビットが1つのボタン)。
 * 「今押された」ボタンを見分けるために、読むたびに覚えておく */
static WORD prev_buttons = 0;

#define CONFIRM_CANDIDATE_COUNT 10  /* 決定ボタンにできるボタンの数 */

/* 決定ボタンにできるボタン。同時に押されたときは、この並びで先にあるほうを選ぶ。
 * 十字キーは番号選びに使うので入れない。LT / RT はボタンではなく
 * 押しこみ具合の数値で届くので、ここでは扱えない */
static const WORD CONFIRM_CANDIDATES[CONFIRM_CANDIDATE_COUNT] = {
    XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B, XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y,
    XINPUT_GAMEPAD_LEFT_SHOULDER, XINPUT_GAMEPAD_RIGHT_SHOULDER,
    XINPUT_GAMEPAD_START, XINPUT_GAMEPAD_BACK,
    XINPUT_GAMEPAD_LEFT_THUMB, XINPUT_GAMEPAD_RIGHT_THUMB
};

/* button: CONFIRM_CANDIDATES のどれか1つ */
static void print_button_name(WORD button)
{
    switch (button) {
    case XINPUT_GAMEPAD_A:              printf("A");                    break;
    case XINPUT_GAMEPAD_B:              printf("B");                    break;
    case XINPUT_GAMEPAD_X:              printf("X");                    break;
    case XINPUT_GAMEPAD_Y:              printf("Y");                    break;
    case XINPUT_GAMEPAD_LEFT_SHOULDER:  printf("LB");                   break;
    case XINPUT_GAMEPAD_RIGHT_SHOULDER: printf("RB");                   break;
    case XINPUT_GAMEPAD_START:          printf("START");                break;
    case XINPUT_GAMEPAD_BACK:           printf("BACK");                 break;
    case XINPUT_GAMEPAD_LEFT_THUMB:     printf("左スティック押しこみ"); break;
    case XINPUT_GAMEPAD_RIGHT_THUMB:    printf("右スティック押しこみ"); break;
    default:                            printf("?");                    break;
    }
}

/* 今押しっぱなしのボタンを「もう押されたもの」として覚え、
 * 前の場面で押したボタンを次の場面で拾わないようにする */
static void forget_held_buttons(void)
{
    XINPUT_STATE state;
    if (XInputGetState(0, &state) == ERROR_SUCCESS) {
        prev_buttons = state.Gamepad.wButtons;
    } else {
        prev_buttons = 0;
    }
}

/*
 * wait_new_press: コントローラーのボタンが新しく押されるまで待つ
 * 受け取るもの: なし
 * 返すもの:     今回新しく押されたボタン(1ビットが1つのボタン)。
 *               外れたコントローラーがつながり直したときは 0
 * 変えるもの:   prev_buttons。外れたら「つなぎ直してください」と表示する
 *
 * コントローラーは scanf のように「入力を待つ」ことができないので、
 * 16ミリ秒ごとにボタンの状態を読み、前回と比べて「今押された」ボタンだけを拾う。
 * こうしないと、押しっぱなしの間ずっと同じボタンを拾い続けてしまう。
 */
static WORD wait_new_press(void)
{
    XINPUT_STATE state;
    WORD         now;              /* 今押されているボタン */
    WORD         pressed;          /* 今回新しく押されたボタン */
    bool         connected = true;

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
            prev_buttons = now;    /* つなぎ直したときに押していたボタンは拾わない */
            return 0;
        }
        pressed      = now & ~prev_buttons;
        prev_buttons = now;
        if (pressed != 0) {
            return pressed;
        }
    }
}

/*
 * input_setup_confirm_button: 最初に押されたボタンを決定ボタンにする
 * 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   confirm_button。決まったボタンを画面に表示する
 */
void input_setup_confirm_button(void)
{
    WORD pressed;
    int  i;

    forget_held_buttons();
    printf("決定ボタンの設定\n");
    printf("決定ボタンにしたいボタンを押してください\n");

    while (true) {
        pressed = wait_new_press();
        if (pressed == 0) {
            printf("決定ボタンにしたいボタンを押してください\n");
            continue;
        }
        for (i = 0; i < CONFIRM_CANDIDATE_COUNT; i++) {
            if (pressed & CONFIRM_CANDIDATES[i]) {
                confirm_button = CONFIRM_CANDIDATES[i];
                printf("決定ボタンを ");
                print_button_name(confirm_button);
                printf(" にしました。\n");
                return;
            }
        }
        /* 十字キーなど、決定ボタンにできないボタンだけが押されたときは待ち続ける */
    }
}

/*
 * ask_number_by_controller: コントローラーで min〜max の番号を選んでもらう
 * 受け取るもの: min 受け付ける最小の番号 / max 受け付ける最大の番号
 * 返すもの:     選ばれた番号(必ず min〜max の範囲)
 * 変えるもの:   コントローラーを読む(十字キーで番号を変え、決定ボタンで決める)
 */
static int ask_number_by_controller(int min, int max)
{
    WORD pressed;
    int  number = min;

    /* 前の選択で押した決定ボタンがまだ押されていても、すぐ決定しないようにする */
    forget_held_buttons();

    printf("(十字キーで選ぶ / ");
    print_button_name(confirm_button);
    printf(" で決定)\n");
    printf("> [ %d ]", number);
    fflush(stdout);   /* 改行しない表示は、すぐ画面に出るように押し出す */

    while (true) {
        pressed = wait_new_press();
        if (pressed == 0) {           /* つながり直したので、今の番号を出し直す */
            printf("> [ %d ]", number);
            fflush(stdout);
            continue;
        }
        if (pressed & confirm_button) {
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
 * input_ask_number: min〜max の番号を入力してもらう
 * 受け取るもの: min 受け付ける最小の番号 / max 受け付ける最大の番号
 * 返すもの:     入力された番号(必ず min〜max の範囲)
 * 変えるもの:   キーボードから読む。入力が終わっていたらゲームを終了する
 *               (コントローラーに切り替えてあれば、コントローラーから読む)
 */
int input_ask_number(int min, int max)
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
