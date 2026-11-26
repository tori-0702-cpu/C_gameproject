/*
 * B_setting.h
 * 職業ごとの初期ステータスと職業名、難易度による敵の補正。
 * 担当: 担当B
 */
#ifndef SETTING_H
#define SETTING_H

#include "A_character.h"

/* ==================== 職業 ==================== */

/*
 * job_apply_stats
 * 役割      : 職業ごとのHP・MP・攻撃・防御%・回避%・回復回数・覚える魔法を設定する
 *             HPとMPは最大値まで満タンにする。JOB_ENEMY のときは何もしない
 * 受け取るデータ:
 *   c   : 設定するキャラクター(中身を書き換える)
 *   job : 職業
 * 返すデータ:
 *   なし
 * 担当      : 担当B
 */
void job_apply_stats(Character* c, JobType job);

/*
 * job_name
 * 役割      : 職業名の文字列を返す
 * 受け取るデータ:
 *   job : 職業
 * 返すデータ:
 *   「勇者」などの職業名(JOB_ENEMY は「敵」)
 * 担当      : 担当B
 */
const char* job_name(JobType job);

/* ==================== 難易度 ==================== */

/*
 * difficulty_apply_enemy
 * 役割      : 敵の max_hp と hp を難易度の%倍にする(hard は敵のHPを大きく上げる)
 * 受け取るデータ:
 *   enemy : 補正する敵(中身を書き換える)
 *   diff  : 難易度
 * 返すデータ:
 *   なし
 * 担当      : 担当B
 */
void difficulty_apply_enemy(Character* enemy, Difficulty diff);

/*
 * difficulty_name
 * 役割      : 難易度の名前を返す
 * 受け取るデータ:
 *   diff : 難易度
 * 返すデータ:
 *   「easy」「normal」「hard」
 * 担当      : 担当B
 */
const char* difficulty_name(Difficulty diff);

#endif /* SETTING_H */
