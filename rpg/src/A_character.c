/*
 * A_character.c
 * Character 構造体の基本操作。
 * 担当: 担当A
 */
#include <string.h>
#include "A_character.h"
#include "B_setting.h"

/* キャラクターを初期化する(詳細は A_character.h) */
void character_init(Character* c, const char* name, JobType job)
{
    /* まず全項目を0にする(状態異常なし・バフなし・魔法を覚えていない状態) */
    memset(c, 0, sizeof(Character));

    /* 名前をコピーする。最後は必ず '\0' で終わらせる */
    strncpy(c->name, name, NAME_MAX_LEN - 1);
    c->name[NAME_MAX_LEN - 1] = '\0';

    /* 職業ごとのステータスを設定する */
    c->job = job;
    c->status = STATUS_NONE;
    job_apply_stats(c, job);
}

/* 生きているか調べる(詳細は A_character.h) */
int character_is_alive(const Character* c)
{
    if (c->hp >= 1) {
        return 1;
    }
    return 0;
}

/* HPを減らす(詳細は A_character.h) */
int character_take_damage(Character* c, int damage)
{
    /* 残りHPより大きいダメージは、残りHPまでに抑える */
    if (damage > c->hp) {
        damage = c->hp;
    }
    if (damage < 0) {
        damage = 0;
    }
    c->hp = c->hp - damage;
    return damage;
}

/* HPを回復する(詳細は A_character.h) */
int character_heal_hp(Character* c, int amount)
{
    /* 最大HPを超える分は回復しない */
    if (c->hp + amount > c->max_hp) {
        amount = c->max_hp - c->hp;
    }
    if (amount < 0) {
        amount = 0;
    }
    c->hp = c->hp + amount;
    return amount;
}

/* 防御の軽減を適用する(詳細は A_character.h) */
int character_reduce_damage(const Character* defender, int base)
{
    int rate;
    int damage;

    /* 軽減率を決める。防御中なら倍にする */
    rate = defender->defense_percent;
    if (defender->is_defending == 1) {
        rate = rate * DEFEND_MULTIPLIER;
    }
    /* 軽減率には上限がある */
    if (rate > DEFENSE_CAP_PERCENT) {
        rate = DEFENSE_CAP_PERCENT;
    }

    /* 軽減した後のダメージを整数で計算する */
    damage = base * (PERCENT_MAX - rate) / PERCENT_MAX;
    if (damage < DAMAGE_MIN) {
        damage = DAMAGE_MIN;
    }
    return damage;
}
