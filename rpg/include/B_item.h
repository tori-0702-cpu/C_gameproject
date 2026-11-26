/*
 * B_item.h
 * アイテムの入手と使用。所持数は Game.items[ITEM_COUNT] に入っている。
 * 担当: 担当B
 */
#ifndef ITEM_H
#define ITEM_H

#include "A_character.h"

/*
 * item_random
 * 役割      : ランダムなアイテムを1つ選ぶ(今は金りんごのみ)
 * 受け取るデータ:
 *   なし
 * 返すデータ:
 *   選んだアイテムの種類
 * 担当      : 担当B
 */
ItemType item_random(void);

/*
 * item_add
 * 役割      : アイテムを1個入手する
 * 受け取るデータ:
 *   items : 所持数の配列(中身を書き換える)
 *   type  : 入手するアイテム
 * 返すデータ:
 *   入手できたら1、すでに上限 ITEM_MAX_STOCK 個なら0
 * 担当      : 担当B
 */
int item_add(int items[], ItemType type);

/*
 * item_use
 * 役割      : アイテムを1個使う。使ったら所持数を1減らす
 * 受け取るデータ:
 *   c     : アイテムを使うキャラクター(HPを書き換える)
 *   items : 所持数の配列(中身を書き換える)
 *   type  : 使うアイテム
 * 返すデータ:
 *   回復した量(持っていなければ0)
 * 担当      : 担当B
 */
int item_use(Character* c, int items[], ItemType type);

/*
 * item_name
 * 役割      : アイテムの名前を返す
 * 受け取るデータ:
 *   type : アイテムの種類
 * 返すデータ:
 *   アイテム名(「金りんご」など)
 * 担当      : 担当B
 */
const char* item_name(ItemType type);

/*
 * item_menu
 * 役割      : 持っているアイテムを「1: 金りんご(x2)  0: 戻る」と表示して選ばせる
 *             (追加した関数。戦闘中とフィールドの両方で使うため)
 * 受け取るデータ:
 *   items : 所持数の配列
 * 返すデータ:
 *   選んだアイテムの種類。「戻る」を選んだか、何も持っていなければ ITEM_COUNT
 * 担当      : 担当B
 */
ItemType item_menu(const int items[]);

#endif /* ITEM_H */
