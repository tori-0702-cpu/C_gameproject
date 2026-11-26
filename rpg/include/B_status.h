/*
 * B_status.h
 * 状態異常(毒・混乱)とバフの残りターンの管理。
 * 担当: 担当B
 */
#ifndef STATUS_H
#define STATUS_H

#include "A_character.h"

/*
 * status_apply
 * 役割      : 状態異常と残りターンを設定する
 *             同じ状態異常にかかっていれば、残りターンを長い方にする
 *             違う状態異常にかかっていれば、新しい方で上書きする(状態異常は1種類だけ)
 *             毒のダメージ量(poison_damage)はここでは設定しない(magic_cast が設定する)
 * 受け取るデータ:
 *   c     : 状態異常にかかるキャラクター(中身を書き換える)
 *   type  : 状態異常の種類
 *   turns : 残りターン
 * 返すデータ:
 *   なし
 * 担当      : 担当B
 */
void status_apply(Character* c, StatusType type, int turns);

/*
 * status_tick
 * 役割      : ターン終了時の処理
 *             毒なら poison_damage のダメージ(防御は無視)を与える
 *             状態異常の残りターンを1減らし、0になったら解除する
 *             バフの残りターンも1減らす
 * 受け取るデータ:
 *   c : 処理するキャラクター(中身を書き換える)
 * 返すデータ:
 *   そのターンに毒で受けたダメージ(毒でなければ0)
 * 担当      : 担当B
 */
int status_tick(Character* c);

/*
 * status_name
 * 役割      : 状態異常の名前を返す
 * 受け取るデータ:
 *   type : 状態異常の種類
 * 返すデータ:
 *   「毒」「混乱」「なし」
 * 担当      : 担当B
 */
const char* status_name(StatusType type);

#endif /* STATUS_H */
