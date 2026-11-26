/*
 * B_setting.c
 * 職業ごとの初期ステータスと、難易度による敵の補正。
 * 担当: 担当B
 */
#include "B_setting.h"

/* ==================== 職業 ==================== */

/* 職業1つ分の初期データ(このファイルの中だけで使う表の形) */
typedef struct {
    const char* name;                    /* 職業名 */
    int         hp;                      /* 最大HP */
    int         mp;                      /* 最大MP */
    int         attack;                  /* 攻撃力 */
    int         defense_percent;         /* 防御力(%) */
    int         dodge_percent;           /* 回避率(%) */
    int         heal_count;              /* 回復魔法を使える回数 */
    int         known_magic[MAGIC_COUNT]; /* 覚える魔法(並び: 炎, 毒, 混乱, バフ, 回復) */
} JobData;

/* 職業の表。並び順は JobType と同じ */
static const JobData JOB_TABLE[JOB_COUNT] = {
    /* 勇者: バフだけ覚える */
    { "勇者", HERO_HP, HERO_MP, HERO_ATTACK, HERO_DEFENSE_PERCENT,
      HERO_DODGE_PERCENT, 0, { 0, 0, 0, 1, 0 } },
    /* 魔女: すべての魔法を覚える。回復は WITCH_HEAL_MAX_COUNT 回まで */
    { "魔女", WITCH_HP, WITCH_MP, WITCH_ATTACK, WITCH_DEFENSE_PERCENT,
      WITCH_DODGE_PERCENT, WITCH_HEAL_MAX_COUNT, { 1, 1, 1, 1, 1 } },
    /* タンク: 魔法なし */
    { "タンク", TANK_HP, TANK_MP, TANK_ATTACK, TANK_DEFENSE_PERCENT,
      TANK_DODGE_PERCENT, 0, { 0, 0, 0, 0, 0 } },
    /* 毒使い: 毒と混乱を覚える */
    { "毒使い", POISONER_HP, POISONER_MP, POISONER_ATTACK, POISONER_DEFENSE_PERCENT,
      POISONER_DODGE_PERCENT, 0, { 0, 1, 1, 0, 0 } }
};

/* 職業のステータスを設定する(詳細は B_setting.h) */
void job_apply_stats(Character* c, JobType job)
{
    int i;

    /* 敵の職業は表にないので何もしない(敵のステータスは enemy_create が設定する) */
    if (job < 0 || job >= JOB_COUNT) {
        return;
    }

    /* 表の値をコピーする */
    c->job             = job;
    c->max_hp          = JOB_TABLE[job].hp;
    c->hp              = c->max_hp;
    c->max_mp          = JOB_TABLE[job].mp;
    c->mp              = c->max_mp;
    c->attack          = JOB_TABLE[job].attack;
    c->defense_percent = JOB_TABLE[job].defense_percent;
    c->dodge_percent   = JOB_TABLE[job].dodge_percent;
    c->heal_left       = JOB_TABLE[job].heal_count;
    for (i = 0; i < MAGIC_COUNT; i++) {
        c->known_magic[i] = JOB_TABLE[job].known_magic[i];
    }
}

/* 職業名を返す(詳細は B_setting.h) */
const char* job_name(JobType job)
{
    if (job < 0 || job >= JOB_COUNT) {
        return "敵";
    }
    return JOB_TABLE[job].name;
}

/* ==================== 難易度 ==================== */

/* 難易度ごとの敵HP補正(%)。並び順は Difficulty と同じ */
static const int ENEMY_HP_PERCENT[DIFF_COUNT] = {
    ENEMY_HP_PERCENT_EASY,
    ENEMY_HP_PERCENT_NORMAL,
    ENEMY_HP_PERCENT_HARD
};

/* 難易度の名前。並び順は Difficulty と同じ */
static const char* DIFFICULTY_NAMES[DIFF_COUNT] = {
    "easy",
    "normal",
    "hard"
};

/* 敵のHPを難易度で補正する(詳細は B_setting.h) */
void difficulty_apply_enemy(Character* enemy, Difficulty diff)
{
    enemy->max_hp = enemy->max_hp * ENEMY_HP_PERCENT[diff] / PERCENT_MAX;
    /* 補正してもHPは最低1にする */
    if (enemy->max_hp < 1) {
        enemy->max_hp = 1;
    }
    enemy->hp = enemy->max_hp;
}

/* 難易度の名前を返す(詳細は B_setting.h) */
const char* difficulty_name(Difficulty diff)
{
    return DIFFICULTY_NAMES[diff];
}
