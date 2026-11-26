/*
 * A_battle.h
 * 戦闘の処理(ダメージ計算、行動メニュー、ターンの進行)。
 * 担当: 担当A
 */
#ifndef BATTLE_H
#define BATTLE_H

#include "A_character.h"
#include "C_game.h"

/*
 * battle_calc_damage
 * 役割      : 物理攻撃のダメージを計算する(画面表示はしない)
 *             1. 防御側の dodge_percent の確率で回避 → 0
 *             2. 基礎ダメージ = attack(バフ中は MAGIC_BUFF_ATTACK_PERCENT %上乗せ)
 *                に ±DAMAGE_BLUR_PERCENT %の乱数をかける
 *             3〜4. character_reduce_damage で防御の軽減をかける
 * 受け取るデータ:
 *   attacker : 攻撃側
 *   defender : 防御側
 * 返すデータ:
 *   与えるダメージ(回避されたら0、それ以外は DAMAGE_MIN 以上)
 * 担当      : 担当A
 */
int battle_calc_damage(const Character* attacker, const Character* defender);

/*
 * battle_build_action_menu
 * 役割      : 今選べる行動の一覧を作る
 *             物理攻撃: 魔女以外は常に可。魔女は phys_used が0のとき
 *             防御    : 常に可
 *             アイテム: 所持数が1以上のアイテムがある
 *             魔法    : 使える魔法が1つ以上ある
 *             上の行動が1つも選べないときだけ、ACT_SKIP 1つを入れて1を返す
 * 受け取るデータ:
 *   c     : 行動するキャラクター
 *   items : アイテムの所持数の配列(仕様書から追加した引数。アイテムの有無を調べるため)
 *   out   : 選べる行動を入れる配列(ACTION_MENU_MAX 個以上の大きさ。中身を書き換える)
 * 返すデータ:
 *   選べる行動の数(1以上)
 * 担当      : 担当A
 */
int battle_build_action_menu(const Character* c, const int items[], ActionType out[]);

/*
 * battle_player_turn
 * 役割      : プレイヤーの1回分の行動
 *             メニュー表示 → 番号入力 → 行動の実行
 *             混乱中は行動メニューを出さず、選べる行動からランダムに1つ選ぶ
 *             (魔女は、ほかの行動があれば物理攻撃を選ばない。MPが0になって戦えなくなるため)
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(player, enemy, items を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void battle_player_turn(Game* g);

/*
 * battle_enemy_turn
 * 役割      : 敵の1回分の行動
 *             ENEMY_WEIGHT_* の重みで行動を抽選して実行する
 *             魔法が当たっても使える魔法がなければ物理攻撃にする
 *             混乱中は攻撃・防御・魔法から等確率で選ぶ
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(player, enemy を書き換える)
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void battle_enemy_turn(Game* g);

/*
 * battle_run
 * 役割      : 1回の戦闘を最初から最後まで行う
 *             敵の生成と難易度補正、アイテム入手、先攻決定、ターンの繰り返し、
 *             ターン終了時の status_tick、勝敗表示
 * 受け取るデータ:
 *   g : ゲーム全体のデータ(field と boss_ready で敵を決める。中身を書き換える)
 * 返すデータ:
 *   プレイヤーが勝てば1、負ければ0(相打ちも負け)
 * 担当      : 担当A
 */
int battle_run(Game* g);

#endif /* BATTLE_H */
