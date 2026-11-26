/*
 * B_status.c
 * 状態異常とバフの管理。
 * 担当: 担当B
 */
#include "B_status.h"

/* 状態異常を設定する(詳細は B_status.h) */
void status_apply(Character* c, StatusType type, int turns)
{
    /* 同じ状態異常なら、残りターンを長い方にするだけ */
    if (c->status == type) {
        if (turns > c->status_turns) {
            c->status_turns = turns;
        }
        return;
    }

    /* 違う状態異常なら上書きする */
    c->status = type;
    c->status_turns = turns;

    /* 毒でなくなったら、毒のダメージ量も0に戻す */
    if (type != STATUS_POISON) {
        c->poison_damage = 0;
    }
}

/* ターン終了時の処理(詳細は B_status.h) */
int status_tick(Character* c)
{
    int damage = 0;

    /* 毒ならダメージを与える */
    if (c->status == STATUS_POISON) {
        damage = character_take_damage(c, c->poison_damage);
    }

    /* 状態異常の残りターンを減らし、0になったら解除する */
    if (c->status != STATUS_NONE) {
        c->status_turns--;
        if (c->status_turns <= 0) {
            c->status = STATUS_NONE;
            c->status_turns = 0;
            c->poison_damage = 0;
        }
    }

    /* バフの残りターンを減らす */
    if (c->buff_turns > 0) {
        c->buff_turns--;
    }
    return damage;
}

/* 状態異常の名前を返す(詳細は B_status.h) */
const char* status_name(StatusType type)
{
    if (type == STATUS_POISON) {
        return "毒";
    }
    if (type == STATUS_CONFUSION) {
        return "混乱";
    }
    return "なし";
}
