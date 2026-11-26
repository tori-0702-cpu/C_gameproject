/*
 * B_magic.c
 * 魔法の使用条件と効果。
 * 担当: 担当B
 */
#include <stdlib.h>
#include "B_magic.h"
#include "B_status.h"

/* 魔法1つ分のデータ(このファイルの中だけで使う表の形) */
typedef struct {
    const char* name;  /* 魔法名 */
    int         cost;  /* 消費MP */
} MagicData;

/* 魔法の表。並び順は MagicType と同じ */
static const MagicData MAGIC_TABLE[MAGIC_COUNT] = {
    { "炎",   MAGIC_FIRE_COST },
    { "毒",   MAGIC_POISON_COST },
    { "混乱", MAGIC_CONFUSION_COST },
    { "バフ", MAGIC_BUFF_COST },
    { "回復", MAGIC_HEAL_COST }
};

/* 魔法を使えるか調べる(詳細は B_magic.h) */
int magic_can_use(const Character* user, MagicType magic)
{
    /* 覚えていない魔法は使えない */
    if (user->known_magic[magic] != 1) {
        return 0;
    }
    /* MPが足りなければ使えない */
    if (user->mp < MAGIC_TABLE[magic].cost) {
        return 0;
    }
    /* 回復は残り回数がなければ使えない */
    if (magic == MAGIC_HEAL && user->heal_left < 1) {
        return 0;
    }
    return 1;
}

/* 魔法を使う(詳細は B_magic.h) */
int magic_cast(Character* user, Character* target, MagicType magic)
{
    int amount = 0;
    int poison;

    /* MPを消費する */
    user->mp = user->mp - MAGIC_TABLE[magic].cost;

    switch (magic) {
    case MAGIC_FIRE:
        /* 回避判定。かわされたら0を返す */
        if (rand() % PERCENT_MAX < target->dodge_percent) {
            amount = 0;
        } else {
            amount = character_reduce_damage(target, MAGIC_FIRE_POWER);
            amount = character_take_damage(target, amount);
        }
        break;

    case MAGIC_POISON:
        /* 毒のダメージ量を決める。毒使いが使うと強い */
        poison = STATUS_POISON_DAMAGE;
        if (user->job == JOB_POISONER) {
            poison = poison * POISONER_POISON_MULTIPLIER;
        }
        status_apply(target, STATUS_POISON, STATUS_POISON_TURNS);
        target->poison_damage = poison;
        break;

    case MAGIC_CONFUSION:
        status_apply(target, STATUS_CONFUSION, STATUS_CONFUSION_TURNS);
        break;

    case MAGIC_BUFF:
        user->buff_turns = MAGIC_BUFF_TURNS;
        break;

    case MAGIC_HEAL:
        amount = character_heal_hp(user, MAGIC_HEAL_AMOUNT);
        if (user->job == JOB_WITCH) {
            user->heal_left--;
        }
        break;

    default:
        break;
    }
    return amount;
}

/* 使える魔法を一覧にする(詳細は B_magic.h) */
int magic_list_usable(const Character* user, MagicType out[])
{
    int count = 0;
    int i;

    for (i = 0; i < MAGIC_COUNT; i++) {
        if (magic_can_use(user, (MagicType)i) == 1) {
            out[count] = (MagicType)i;
            count++;
        }
    }
    return count;
}

/* 魔法の名前を返す(詳細は B_magic.h) */
const char* magic_name(MagicType magic)
{
    return MAGIC_TABLE[magic].name;
}

/* 魔法の消費MPを返す(詳細は B_magic.h) */
int magic_cost(MagicType magic)
{
    return MAGIC_TABLE[magic].cost;
}
