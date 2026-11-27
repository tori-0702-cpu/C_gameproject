/*
 * job.c  ―― 職業・スキル・敵のデータ表(担当: B)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・配列: 同じ型のデータを番号付きで並べたもの。
 *     int a[3] = {10, 20, 30};  なら a[0] が 10、a[2] が 30 です。
 *   構造体の配列も同じで、HERO_TABLE[JOB_MAGE] は「魔法使いのデータ」になります。
 *   (enum は整数なので、JOB_MAGE は 1 として添字に使えます)
 * ・2次元配列: 配列の配列。SKILL_TABLE[職業][何番目] で1つのスキルを取り出します。
 * ・const: 「書き換えない」という印。表の中身はゲーム中に変わらないので付けています。
 * ・static: このファイルの中だけで使う印。他の人は表を直接触れず、
 *   下の3つの関数を通してだけデータを受け取れます(カプセル化)。
 * ・構造体を return すると「コピー」が返ります。受け取った側がHPを減らしても、
 *   この表の中身は変わりません。だから何度でも同じ初期ステータスを作れます。
 *
 * 数値を調整したいときは、このファイルの表だけを書き換えれば済みます。
 */
#include "rpg.h"

/* 職業の表。並び順は enum JobId と同じ(戦士, 魔法使い, 僧侶) */
static const Character HERO_TABLE[JOB_COUNT] = {
    /*  name        hp  max_hp sp max_sp attack defense job        */
    { "戦士",       50, 50,     6,  6,   14,    7,      JOB_WARRIOR },
    { "魔法使い",   36, 36,    16, 16,    9,    4,      JOB_MAGE    },
    { "僧侶",       42, 42,    12, 12,   11,    6,      JOB_PRIEST  },
};

/* スキルの表。SKILL_TABLE[職業][0 か 1] */
static const Skill SKILL_TABLE[JOB_COUNT][SKILLS_PER_JOB] = {
    /*   name          sp_cost effect         power */
    { { "強打",         3,     SKILL_ATTACK,  10 },     /* 戦士 */
      { "けむり玉",     2,     SKILL_ESCAPE,   0 } },
    { { "ファイア",     4,     SKILL_ATTACK,  16 },     /* 魔法使い */
      { "けむり玉",     2,     SKILL_ESCAPE,   0 } },
    { { "ヒール",       4,     SKILL_HEAL,    18 },     /* 僧侶 */
      { "ホーリー",     3,     SKILL_ATTACK,   8 } },
};

/* 敵の表。並び順が戦う順番(0戦目, 1戦目, 2戦目) */
static const Character ENEMY_TABLE[STAGE_COUNT] = {
    /*  name        hp  max_hp sp max_sp attack defense job      */
    { "スライム",   20, 20,     0,  0,   10,    3,      JOB_NONE },
    { "ゴブリン",   32, 32,     0,  0,   13,    5,      JOB_NONE },
    { "魔王",       50, 50,     0,  0,   15,    6,      JOB_NONE },
};

/*
 * job_create_hero: 選ばれた職業の勇者を作る
 * 受け取るもの: job 職業(JOB_WARRIOR / JOB_MAGE / JOB_PRIEST)
 * 返すもの:     その職業の初期ステータスの勇者
 * 変えるもの:   なし
 */
Character job_create_hero(JobId job)
{
    /* 範囲外の番号で配列を読むと壊れたデータが出るので、念のため戦士にする */
    if (job < 0 || job >= JOB_COUNT) {
        job = JOB_WARRIOR;
    }
    return HERO_TABLE[job];
}

/*
 * job_get_skill: 職業が持つスキルを1つ取り出す
 * 受け取るもの: job 職業 / index 何番目のスキルか(0 〜 SKILLS_PER_JOB-1)
 * 返すもの:     スキル1つ分のデータ
 * 変えるもの:   なし
 */
Skill job_get_skill(JobId job, int index)
{
    if (job < 0 || job >= JOB_COUNT) {
        job = JOB_WARRIOR;
    }
    if (index < 0 || index >= SKILLS_PER_JOB) {
        index = 0;
    }
    return SKILL_TABLE[job][index];
}

/*
 * job_create_enemy: 何戦目かに合わせて敵を作る
 * 受け取るもの: stage 何戦目か(0 〜 STAGE_COUNT-1)
 * 返すもの:     その敵の初期ステータス
 * 変えるもの:   なし
 */
Character job_create_enemy(int stage)
{
    if (stage < 0 || stage >= STAGE_COUNT) {
        stage = 0;
    }
    return ENEMY_TABLE[stage];
}
