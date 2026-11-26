/*
 * C_game.h
 * ゲーム全体のデータ(Game 構造体)と、状態遷移の処理。
 * 担当: 担当C
 */
#ifndef GAME_H
#define GAME_H

#include "A_character.h"

/* ゲーム全体のデータ。main で1つだけ宣言し、ポインタで全処理に渡す */
typedef struct {
    GameStateType state;                 /* 現在のゲーム状態 */
    FieldType     field;                 /* 現在のフィールド */
    Difficulty    difficulty;            /* 選んだ難易度 */
    int           field_wins;            /* 現在のフィールドでの勝利数 */
    int           boss_ready;            /* 1: 次の戦闘は魔王 */
    int           turn;                  /* 戦闘中のターン数 */
    Character     player;                /* プレイヤー */
    Character     enemy;                 /* 現在の敵 */
    int           items[ITEM_COUNT];     /* アイテムごとの所持数 */
} Game;

/*
 * game_init
 * 役割      : ゲームを最初の状態にする
 *             状態を STATE_TITLE、フィールドを野原、勝利数0、アイテム0にする
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(中身を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void game_init(Game* g);

/*
 * game_create_player
 * 役割      : 名前入力 → 職業選択 → 難易度選択を行い、player と difficulty を設定する
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(player と difficulty を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void game_create_player(Game* g);

/*
 * game_after_battle
 * 役割      : 戦闘の後の処理
 *             勝ち: HPを最大HPの RECOVER_AFTER_BATTLE_PERCENT %、MPを最大MPの
 *                   RECOVER_MP_AFTER_BATTLE_PERCENT %回復、状態異常・バフ・防御を解除、
 *                   勝利数+1。魔王に勝てば STATE_CLEAR、それ以外は STATE_FIELD
 *             負け: STATE_GAMEOVER
 * 受け取るデータ:
 *   g          : ゲーム全体のデータ(中身を書き換える)
 *   player_won : battle_run の戻り値(勝ちなら1、負けなら0)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void game_after_battle(Game* g, int player_won);

/*
 * game_run
 * 役割      : state が STATE_END になるまで、状態に応じた処理を繰り返す
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(中身を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void game_run(Game* g);

#endif /* GAME_H */
