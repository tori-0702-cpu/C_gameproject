/*
 * C_field.h
 * フィールド(野原・森・魔王城)の表示と移動、フィールドごとの敵、
 * 探索中に起きるイベント(宝箱・落とし穴・泉)。
 * 担当: 担当C
 */
#ifndef FIELD_H
#define FIELD_H

#include "C_game.h"

/* ==================== フィールド ==================== */

/*
 * field_name
 * 役割      : フィールドの表示名を返す
 * 受け取るデータ:
 *   field : フィールド
 * 返すデータ:
 *   「始まりの野原」「森」「魔王城」
 * 担当      : 担当C
 */
const char* field_name(FieldType field);

/*
 * field_is_cleared
 * 役割      : 現在のフィールドの勝利数が必要数に達しているか調べる
 *             魔王城では、魔王の戦闘に入れる状態か(CASTLE_BATTLES_BEFORE_BOSS 勝したか)を返す
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(field と field_wins を読む)
 * 返すデータ:
 *   達していれば1、まだなら0
 * 担当      : 担当C
 */
int field_is_cleared(const Game* g);

/*
 * field_next
 * 役割      : 次のフィールドへ移り、field_wins を0に戻す
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(field と field_wins を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void field_next(Game* g);

/*
 * field_menu
 * 役割      : 場所・勝利数・ステータスを表示し、
 *             「1: 探索する  2: アイテムを使う  3: 次の場所へ進む(魔王城では 魔王に挑む)」を出す
 *             3番は field_is_cleared が1のときだけ出す
 *             選択に応じて g->state を変える(探索 → STATE_EVENT か STATE_BATTLE)
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(中身を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void field_menu(Game* g);

/* ==================== 敵 ==================== */

/*
 * enemy_pick
 * 役割      : そのフィールドの敵リストから、ランダムに1体の番号を選ぶ
 * 受け取るデータ:
 *   field : フィールド
 * 返すデータ:
 *   敵リストの番号(0〜そのフィールドの敵の数-1。最大で ENEMIES_PER_FIELD-1)
 * 担当      : 担当C
 */
int enemy_pick(FieldType field);

/*
 * enemy_create
 * 役割      : 敵リストの値で敵のステータスを設定する。職業は JOB_ENEMY
 *             難易度の補正はここではしない(difficulty_apply_enemy で行う)
 * 受け取るデータ:
 *   enemy   : 作る敵(中身を書き換える)
 *   field   : フィールド
 *   index   : 敵リストの番号(enemy_pick の戻り値)
 *   is_boss : 1なら field と index は使わず魔王を作る
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void enemy_create(Character* enemy, FieldType field, int index, int is_boss);

/* ==================== イベント ==================== */

/*
 * event_roll
 * 役割      : 宝箱・落とし穴・泉を EVENT_*_WEIGHT の重みで抽選する
 *             (イベントが起きるかどうかは field_menu 側で判定する)
 * 受け取るデータ:
 *   なし
 * 返すデータ:
 *   選ばれたイベントの種類
 * 担当      : 担当C
 */
EventType event_roll(void);

/*
 * event_apply
 * 役割      : イベントの効果を適用し、結果を表示する
 *             宝箱    : 金りんごを1個入手(item_add)
 *             落とし穴: EVENT_TRAP_DAMAGE のダメージ(防御・回避は無視。HPは1未満にしない)
 *             泉      : HPを EVENT_SPRING_HP、MPを EVENT_SPRING_MP 回復(最大値は超えない)
 * 受け取るデータ:
 *   g    : ゲーム全体のデータ(player と items を書き換える)
 *   type : イベントの種類
 * 返すデータ:
 *   なし
 * 担当      : 担当C
 */
void event_apply(Game* g, EventType type);

#endif /* FIELD_H */
