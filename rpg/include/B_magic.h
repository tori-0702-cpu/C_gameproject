/*
 * B_magic.h
 * 魔法の使用条件と効果。
 * 担当: 担当B
 */
#ifndef MAGIC_H
#define MAGIC_H

#include "A_character.h"

/*
 * magic_can_use
 * 役割      : その魔法を今使えるか調べる
 *             条件: 覚えている(known_magic が1)、MPが消費量以上、
 *                   回復なら heal_left が1以上
 * 受け取るデータ:
 *   user  : 使う人
 *   magic : 魔法の種類
 * 返すデータ:
 *   使えれば1、使えなければ0
 * 担当      : 担当B
 */
int magic_can_use(const Character* user, MagicType magic);

/*
 * magic_cast
 * 役割      : 魔法を使う。MPを消費して効果を適用する(画面表示はしない)
 *             炎  : 相手に回避判定あり。MAGIC_FIRE_POWER に防御の軽減をかけたダメージ
 *             毒  : 相手を毒にする。使用者が毒使いならダメージが POISONER_POISON_MULTIPLIER 倍
 *             混乱: 相手を混乱させる
 *             バフ: 自分の buff_turns を MAGIC_BUFF_TURNS にする
 *             回復: 自分のHPを MAGIC_HEAL_AMOUNT 回復。魔女は heal_left を1減らす
 * 受け取るデータ:
 *   user   : 使う人(MPなどを書き換える)
 *   target : 相手(炎・毒・混乱の対象。中身を書き換える)
 *   magic  : 魔法の種類
 * 返すデータ:
 *   効果量。炎はダメージ(回避されたら0)、回復は回復量、状態異常・バフは0
 * 担当      : 担当B
 */
int magic_cast(Character* user, Character* target, MagicType magic);

/*
 * magic_list_usable
 * 役割      : 今使える魔法を一覧にする
 * 受け取るデータ:
 *   user : 使う人
 *   out  : 使える魔法を入れる配列(MAGIC_COUNT 個以上の大きさ。中身を書き換える)
 * 返すデータ:
 *   使える魔法の数(0なら行動メニューに「魔法」を出さない)
 * 担当      : 担当B
 */
int magic_list_usable(const Character* user, MagicType out[]);

/*
 * magic_name
 * 役割      : 魔法の名前を返す
 * 受け取るデータ:
 *   magic : 魔法の種類
 * 返すデータ:
 *   魔法名(「炎」など)
 * 担当      : 担当B
 */
const char* magic_name(MagicType magic);

/*
 * magic_cost
 * 役割      : 魔法の消費MPを返す(追加した関数。メニューに消費MPを表示するため)
 * 受け取るデータ:
 *   magic : 魔法の種類
 * 返すデータ:
 *   消費MP
 * 担当      : 担当B
 */
int magic_cost(MagicType magic);

#endif /* MAGIC_H */
