/*
 * A_character.h
 * プレイヤーと敵の両方を表す Character 構造体と、その基本操作。
 * 担当: 担当A
 */
#ifndef CHARACTER_H
#define CHARACTER_H

#include "A_common.h"

/* キャラクター1人分のデータ(プレイヤーも敵もこの形) */
typedef struct {
    char       name[NAME_MAX_LEN];       /* 名前(UTF-8。日本語は1文字3バイト) */
    JobType    job;                      /* 職業。敵は JOB_ENEMY */
    int        hp;                       /* 現在HP */
    int        max_hp;                   /* 最大HP */
    int        mp;                       /* 現在MP */
    int        max_mp;                   /* 最大MP(タンクは0) */
    int        attack;                   /* 物理攻撃力 */
    int        defense_percent;          /* 防御力(%): 受けるダメージの軽減率 */
    int        dodge_percent;            /* 回避率(%) */
    int        heal_left;                /* 回復魔法の残り回数(魔女のみ。ゲーム全体で持ち越す) */
    int        phys_used;                /* 1: この戦闘で物理攻撃を使った(魔女のみ有効) */
    int        is_defending;             /* 1: このターン防御コマンドを選んだ */
    int        buff_turns;               /* 攻撃バフの残りターン */
    StatusType status;                   /* 現在の状態異常 */
    int        status_turns;             /* 状態異常の残りターン */
    int        known_magic[MAGIC_COUNT]; /* 1ならその魔法を覚えている */
    int        poison_damage;            /* 毒にかかっているときの1ターンのダメージ */
} Character;

/*
 * character_init
 * 役割      : キャラクターを初期化する(全項目を0にしてから名前と職業を設定)
 * 受け取るデータ:
 *   c    : 初期化する対象(中身を書き換える)
 *   name : 名前(NAME_MAX_LEN - 1 バイトを超える分は切り捨てる)
 *   job  : 職業。内部で job_apply_stats を呼んでステータスを設定する
 * 返すデータ:
 *   なし
 * 担当      : 担当A
 */
void character_init(Character* c, const char* name, JobType job);

/*
 * character_is_alive
 * 役割      : キャラクターが生きているか調べる
 * 受け取るデータ:
 *   c : 調べるキャラクター
 * 返すデータ:
 *   HPが1以上なら1、0以下なら0
 * 担当      : 担当A
 */
int character_is_alive(const Character* c);

/*
 * character_take_damage
 * 役割      : キャラクターのHPをダメージ分だけ減らす
 * 受け取るデータ:
 *   c      : ダメージを受けるキャラクター(中身を書き換える)
 *   damage : 受けるダメージ量(0以上)
 * 返すデータ:
 *   実際に減ったHP(HPは0未満にならない)
 * 担当      : 担当A
 */
int character_take_damage(Character* c, int damage);

/*
 * character_heal_hp
 * 役割      : キャラクターのHPを回復する
 * 受け取るデータ:
 *   c      : 回復するキャラクター(中身を書き換える)
 *   amount : 回復量(0以上)
 * 返すデータ:
 *   実際に回復した量(HPは max_hp を超えない)
 * 担当      : 担当A
 */
int character_heal_hp(Character* c, int amount);

/*
 * character_reduce_damage
 * 役割      : 基礎ダメージに防御側の軽減率を適用する(画面表示はしない)
 *             軽減率 = defense_percent(防御中は DEFEND_MULTIPLIER 倍、上限 DEFENSE_CAP_PERCENT)
 *             ダメージ = base × (PERCENT_MAX − 軽減率) ÷ PERCENT_MAX(最低 DAMAGE_MIN)
 * 受け取るデータ:
 *   defender : ダメージを受ける側(読むだけ)
 *   base     : 軽減する前の基礎ダメージ
 * 返すデータ:
 *   軽減した後のダメージ(DAMAGE_MIN 以上)
 * 担当      : 担当A
 */
int character_reduce_damage(const Character* defender, int base);

#endif /* CHARACTER_H */
