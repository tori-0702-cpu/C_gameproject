/*
 * phase.c  ―― 場面(フェーズ)の移り変わり(担当: C)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・状態遷移: 「今どの場面か」を変数 phase に入れておき、
 *   while と switch で「今の場面の処理をして、次の場面を phase に入れる」を
 *   くり返す書き方です。仕様書の「フェーズの移り変わり」の図と1対1で対応します。
 *     操作方法確認(起動時だけ)→
 *     タイトル → 職業選び → 戦闘 → 結果 →(勝って次の敵がいれば)戦闘 …
 *                                        →(全勝・負け・逃げた)エンディング
 * ・どの場面へ進むかを決めるのは、このファイルだけです。
 *   battle.c や job.c は結果を返すだけで、場面を切り替えません。
 */
#include "rpg.h"

/*
 * select_job: 職業を選んでもらい、その職業の勇者を作る
 * 受け取るもの: なし
 * 返すもの:     選ばれた職業の勇者
 * 変えるもの:   なし(画面表示と入力は view に頼む)
 */
static Character select_job(void)
{
    int i;
    int number;

    /* 各職業の勇者を試しに作って、ステータスを一覧で見せる */
    for (i = 0; i < JOB_COUNT; i++) {
        view_show_job_option(i + 1, job_create_hero((JobId)i));
    }
    number = input_ask_number(1, JOB_COUNT);
    return job_create_hero((JobId)(number - 1));   /* 画面は1から、enum は0から */
}

/*
 * rest_between: 戦闘の合間にひと休みする
 * 受け取るもの: hero 戦闘を終えた勇者
 * 返すもの:     HPを max_hp の半分だけ回復し(上限あり)、SPを全回復した勇者
 * 変えるもの:   なし
 */
static Character rest_between(Character hero)
{
    hero.hp = hero.hp + hero.max_hp / 2;
    if (hero.hp > hero.max_hp) {
        hero.hp = hero.max_hp;
    }
    hero.sp = hero.max_sp;
    return hero;
}

/*
 * phase_run: ゲーム全体をタイトルからエンディングまで進める
 * 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   ゲームを進める(画面表示と入力は view に頼む)
 */
void phase_run(void)
{
    Phase        phase = PHASE_INPUT_SELECT;  /* 今の場面 */
    Character    hero;                 /* 勇者 */
    Character    enemy;                /* 今戦っている敵 */
    BattleResult result;               /* 直前の戦闘の結果 */
    int          stage = 0;            /* 何戦目か(0 から数える) */

    while (phase != PHASE_QUIT) {
        switch (phase) {
        case PHASE_INPUT_SELECT:
            /* ここはまだキーボードで答えてもらう */
            view_show_input_select();
            if (input_ask_number(1, 2) == 1) {
                input_set_mode(INPUT_MODE_KEYBOARD);
                view_show_input_mode(INPUT_MODE_KEYBOARD);
                phase = PHASE_TITLE;
            } else if (input_controller_connected()) {
                input_set_mode(INPUT_MODE_CONTROLLER);
                view_show_input_mode(INPUT_MODE_CONTROLLER);
                input_setup_confirm_button();
                phase = PHASE_TITLE;
            } else {
                view_show_controller_not_found();   /* phase はそのまま: 選び直してもらう */
            }
            break;

        case PHASE_TITLE:
            view_show_title();
            phase = PHASE_JOB_SELECT;
            break;

        case PHASE_JOB_SELECT:
            hero  = select_job();
            stage = 0;
            phase = PHASE_BATTLE;
            break;

        case PHASE_BATTLE:
            enemy  = job_create_enemy(stage);
            result = battle_run(hero, enemy, stage);
            hero   = result.hero;   /* 減ったHPやSPを次の戦闘へ引き継ぐ */
            phase  = PHASE_RESULT;
            break;

        case PHASE_RESULT:
            view_show_battle_end(result, enemy);
            if (result.outcome == OUTCOME_WIN && stage + 1 < STAGE_COUNT) {
                stage = stage + 1;
                hero  = rest_between(hero);
                view_show_rest(hero);
                phase = PHASE_BATTLE;
            } else {
                phase = PHASE_ENDING;   /* 全勝・負け・逃げた のどれか */
            }
            break;

        case PHASE_ENDING:
            view_show_ending(result.outcome);
            view_show_retry_menu();
            if (input_ask_number(1, 2) == 1) {
                phase = PHASE_TITLE;
            } else {
                phase = PHASE_QUIT;
            }
            break;

        case PHASE_QUIT:
            /* while の条件で抜けるので、ここには来ない */
            break;
        }
    }
}
