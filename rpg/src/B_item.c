/*
 * B_item.c
 * アイテムの入手と使用。
 * 担当: 担当B
 */
#include <stdio.h>
#include <stdlib.h>
#include "B_item.h"
#include "A_ui.h"

/* アイテム名の表。並び順は ItemType と同じ */
static const char* ITEM_NAMES[ITEM_COUNT] = {
    "金りんご"
};

/* ランダムなアイテムを選ぶ(詳細は B_item.h) */
ItemType item_random(void)
{
    return (ItemType)(rand() % ITEM_COUNT);
}

/* アイテムを入手する(詳細は B_item.h) */
int item_add(int items[], ItemType type)
{
    /* 上限まで持っていたら入手できない */
    if (items[type] >= ITEM_MAX_STOCK) {
        return 0;
    }
    items[type]++;
    return 1;
}

/* アイテムを使う(詳細は B_item.h) */
int item_use(Character* c, int items[], ItemType type)
{
    int amount = 0;

    /* 持っていなければ何もしない */
    if (items[type] <= 0) {
        return 0;
    }
    items[type]--;

    /* アイテムごとの効果 */
    switch (type) {
    case ITEM_GOLDEN_APPLE:
        amount = character_heal_hp(c, ITEM_GOLDEN_APPLE_HEAL);
        break;
    default:
        break;
    }
    return amount;
}

/* アイテム名を返す(詳細は B_item.h) */
const char* item_name(ItemType type)
{
    return ITEM_NAMES[type];
}

/* 持っているアイテムを選ばせる(詳細は B_item.h) */
ItemType item_menu(const int items[])
{
    ItemType list[ITEM_COUNT]; /* 持っているアイテムの種類の一覧 */
    int count = 0;
    int i;
    int choice;

    /* 1個以上持っているアイテムだけを並べる */
    for (i = 0; i < ITEM_COUNT; i++) {
        if (items[i] > 0) {
            list[count] = (ItemType)i;
            count++;
        }
    }
    if (count == 0) {
        printf("アイテムを持っていない。\n");
        return ITEM_COUNT;
    }

    /* メニューを表示する */
    printf("どのアイテムを使う?\n");
    for (i = 0; i < count; i++) {
        printf("%d: %s(x%d)  ", i + 1, item_name(list[i]), items[list[i]]);
    }
    printf("%d: 戻る\n", MENU_BACK_NUMBER);

    choice = ui_input_number(MENU_BACK_NUMBER, count);
    if (choice == MENU_BACK_NUMBER) {
        return ITEM_COUNT;
    }
    return list[choice - 1];
}
