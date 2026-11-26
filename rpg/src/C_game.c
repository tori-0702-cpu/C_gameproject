/*
 * C_game.c
 * ゲーム全体の流れ(状態遷移)。
 * 担当: 担当C
 */
#include <stdio.h>
#include <string.h>
#include "C_game.h"
#include "A_ui.h"
#include "B_setting.h"
#include "A_battle.h"
#include "C_field.h"

/* ゲームを初期化する(詳細は C_game.h) */
void game_init(Game* g)
{
    int i;

    /* まず全体を0にしてから、1つずつ最初の値を入れる */
    memset(g, 0, sizeof(Game));
    g->state = STATE_TITLE;
    g->field = FIELD_PLAIN;
    g->difficulty = DIFF_NORMAL;
    g->field_wins = 0;
    g->boss_ready = 0;
    g->turn = 0;
    for (i = 0; i < ITEM_COUNT; i++) {
        g->items[i] = 0;
    }
}

/* キャラクターを作る(詳細は C_game.h) */
void game_create_player(Game* g)
{
    char name[NAME_MAX_LEN];
    Character sample;  /* 職業ごとのステータスを表示するための見本 */
    const char* diff_names[DIFF_COUNT];
    int i;
    int job;
    int diff;

    /* ===== 名前 ===== */
    ui_print_line();
    printf("あなたの名前を入力してください\n");
    ui_input_name(name, NAME_MAX_LEN);

    /* ===== 職業 ===== */
    printf("職業を選んでください\n");
    for (i = 0; i < JOB_COUNT; i++) {
        job_apply_stats(&sample, (JobType)i);
        printf("%d: %s  HP %d  MP %d  攻撃 %d  防御 %d%%\n", i + 1, job_name((JobType)i),
               sample.max_hp, sample.max_mp, sample.attack, sample.defense_percent);
    }
    job = ui_input_number(1, JOB_COUNT) - 1;
    character_init(&g->player, name, (JobType)job);

    /* ===== 難易度 ===== */
    printf("難易度を選んでください\n");
    for (i = 0; i < DIFF_COUNT; i++) {
        diff_names[i] = difficulty_name((Difficulty)i);
    }
    ui_print_menu(diff_names, DIFF_COUNT);
    diff = ui_input_number(1, DIFF_COUNT) - 1;
    g->difficulty = (Difficulty)diff;

    /* ===== 確認 ===== */
    printf("\n冒険者が誕生した!(難易度: %s)\n", difficulty_name(g->difficulty));
    ui_print_status(&g->player);
}

/* 戦闘の後の処理(詳細は C_game.h) */
void game_after_battle(Game* g, int player_won)
{
    int amount;
    int mp_amount;

    /* 負けたらゲームオーバー */
    if (player_won == 0) {
        g->state = STATE_GAMEOVER;
        return;
    }

    /* 勝ったらHPとMPを少し回復し、戦闘中の状態を解除する */
    amount = character_heal_hp(&g->player,
                               g->player.max_hp * RECOVER_AFTER_BATTLE_PERCENT / PERCENT_MAX);
    mp_amount = g->player.max_mp * RECOVER_MP_AFTER_BATTLE_PERCENT / PERCENT_MAX;
    if (g->player.mp + mp_amount > g->player.max_mp) {
        mp_amount = g->player.max_mp - g->player.mp;
    }
    g->player.mp = g->player.mp + mp_amount;
    printf("ひと休みしてHPが %d、MPが %d 回復した。\n", amount, mp_amount);
    g->player.status = STATUS_NONE;
    g->player.status_turns = 0;
    g->player.poison_damage = 0;
    g->player.buff_turns = 0;
    g->player.is_defending = 0;
    g->field_wins++;

    /* 魔王に勝ったらクリア */
    if (g->boss_ready == 1) {
        g->state = STATE_CLEAR;
    } else {
        g->state = STATE_FIELD;
    }
}

/* ゲーム全体のループ(詳細は C_game.h) */
void game_run(Game* g)
{
    const char* title_items[TITLE_MENU_QUIT] = { "はじめる", "やめる" };
    int won;

    while (g->state != STATE_END) {
        switch (g->state) {
        case STATE_TITLE:
            ui_print_line();
            printf("        ターン制RPG ~魔王をたおせ~\n");
            ui_print_line();
            ui_print_menu(title_items, TITLE_MENU_QUIT);
            if (ui_input_number(TITLE_MENU_START, TITLE_MENU_QUIT) == TITLE_MENU_START) {
                g->state = STATE_CREATE;
            } else {
                g->state = STATE_END;
            }
            break;

        case STATE_CREATE:
            game_create_player(g);
            g->state = STATE_FIELD;
            break;

        case STATE_FIELD:
            field_menu(g);
            break;

        case STATE_EVENT:
            event_apply(g, event_roll());
            g->state = STATE_FIELD;
            break;

        case STATE_BATTLE:
            won = battle_run(g);
            game_after_battle(g, won);
            break;

        case STATE_CLEAR:
            ui_print_line();
            printf("魔王をたおした! 世界に平和が戻った。\n");
            printf("GAME CLEAR おめでとう、%s!\n", g->player.name);
            g->state = STATE_END;
            break;

        case STATE_GAMEOVER:
            ui_print_line();
            printf("%sは力尽きた…\n", g->player.name);
            printf("GAME OVER\n");
            g->state = STATE_END;
            break;

        default:
            g->state = STATE_END;
            break;
        }
    }
    printf("ゲームを終了します。\n");
}
