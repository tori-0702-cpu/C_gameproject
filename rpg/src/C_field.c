/*
 * C_field.c
 * フィールドの表示と移動、フィールドごとの敵リストと敵の生成、探索中に起きるイベント。
 * 担当: 担当C
 */
#include <stdio.h>
#include <stdlib.h>
#include "C_field.h"
#include "A_ui.h"
#include "B_item.h"

/* ==================== フィールド ==================== */

/* フィールドの表示名。並び順は FieldType と同じ */
static const char* FIELD_NAMES[FIELD_COUNT] = {
    "始まりの野原",
    "森",
    "魔王城"
};

/* フィールドごとの必要勝利数。並び順は FieldType と同じ */
static const int FIELD_BATTLES_TO_CLEAR[FIELD_COUNT] = {
    PLAIN_BATTLES_TO_CLEAR,
    FOREST_BATTLES_TO_CLEAR,
    CASTLE_BATTLES_BEFORE_BOSS
};

/* フィールド名を返す(詳細は C_field.h) */
const char* field_name(FieldType field)
{
    return FIELD_NAMES[field];
}

/* クリア条件を満たしたか調べる(詳細は C_field.h) */
int field_is_cleared(const Game* g)
{
    if (g->field_wins >= FIELD_BATTLES_TO_CLEAR[g->field]) {
        return 1;
    }
    return 0;
}

/* 次のフィールドへ進む(詳細は C_field.h) */
void field_next(Game* g)
{
    /* 魔王城より先はない */
    if (g->field < FIELD_CASTLE) {
        g->field = (FieldType)(g->field + 1);
    }
    g->field_wins = 0;
}

/* フィールドのメニュー(詳細は C_field.h) */
void field_menu(Game* g)
{
    const char* items[FIELD_MENU_NEXT];
    int count;
    int choice;
    ItemType item;
    int amount;

    /* ===== 現在の様子を表示する ===== */
    ui_print_line();
    printf("場所: %s  勝利数 %d/%d\n", field_name(g->field), g->field_wins,
           FIELD_BATTLES_TO_CLEAR[g->field]);
    ui_print_status(&g->player);

    /* ===== メニューを作る。3番はクリア条件を満たしたときだけ ===== */
    items[FIELD_MENU_EXPLORE - 1] = "探索する";
    items[FIELD_MENU_ITEM - 1] = "アイテムを使う";
    count = FIELD_MENU_ITEM;
    if (field_is_cleared(g) == 1) {
        if (g->field == FIELD_CASTLE) {
            items[FIELD_MENU_NEXT - 1] = "魔王に挑む";
        } else {
            items[FIELD_MENU_NEXT - 1] = "次の場所へ進む";
        }
        count = FIELD_MENU_NEXT;
    }
    ui_print_menu(items, count);
    choice = ui_input_number(1, count);

    /* ===== 選んだものを実行する ===== */
    if (choice == FIELD_MENU_EXPLORE) {
        /* EVENT_RATE_PERCENT の確率でイベント、それ以外は戦闘 */
        printf("%sは辺りを探索した…\n", g->player.name);
        if (rand() % PERCENT_MAX < EVENT_RATE_PERCENT) {
            g->state = STATE_EVENT;
        } else {
            g->state = STATE_BATTLE;
        }
    } else if (choice == FIELD_MENU_ITEM) {
        item = item_menu(g->items);
        if (item != ITEM_COUNT) {
            amount = item_use(&g->player, g->items, item);
            printf("%sを使った。HPが %d 回復した。\n", item_name(item), amount);
        }
        /* state は STATE_FIELD のまま(もう一度メニューを出す) */
    } else {
        if (g->field == FIELD_CASTLE) {
            /* 魔王との戦闘へ */
            g->boss_ready = 1;
            g->state = STATE_BATTLE;
        } else {
            field_next(g);
            printf("%sへ進んだ!\n", field_name(g->field));
        }
    }
}

/* ==================== 敵 ==================== */

/* 敵1体分のデータ(このファイルの中だけで使う表の形) */
typedef struct {
    const char* name;                    /* 名前 */
    int         hp;                      /* 最大HP */
    int         mp;                      /* 最大MP */
    int         attack;                  /* 攻撃力 */
    int         defense_percent;         /* 防御力(%) */
    int         known_magic[MAGIC_COUNT]; /* 覚える魔法(並び: 炎, 毒, 混乱, バフ, 回復) */
} EnemyData;

/* フィールドごとの敵リスト。並び順は FieldType と同じ */
static const EnemyData ENEMY_TABLE[FIELD_COUNT][ENEMIES_PER_FIELD] = {
    /* 始まりの野原 */
    {
        { "スライム", ENEMY_SLIME_HP, ENEMY_SLIME_MP, ENEMY_SLIME_ATTACK,
          ENEMY_SLIME_DEFENSE_PERCENT, { 0, 0, 0, 0, 0 } },
        { "ゴブリン", ENEMY_GOBLIN_HP, ENEMY_GOBLIN_MP, ENEMY_GOBLIN_ATTACK,
          ENEMY_GOBLIN_DEFENSE_PERCENT, { 0, 0, 0, 0, 0 } },
        { "野犬", ENEMY_WILD_DOG_HP, ENEMY_WILD_DOG_MP, ENEMY_WILD_DOG_ATTACK,
          ENEMY_WILD_DOG_DEFENSE_PERCENT, { 0, 0, 0, 0, 0 } }
    },
    /* 森 */
    {
        { "オオカミ", ENEMY_WOLF_HP, ENEMY_WOLF_MP, ENEMY_WOLF_ATTACK,
          ENEMY_WOLF_DEFENSE_PERCENT, { 0, 0, 0, 0, 0 } },
        { "毒グモ", ENEMY_SPIDER_HP, ENEMY_SPIDER_MP, ENEMY_SPIDER_ATTACK,
          ENEMY_SPIDER_DEFENSE_PERCENT, { 0, 1, 0, 0, 0 } },
        { "木の精霊", ENEMY_TREANT_HP, ENEMY_TREANT_MP, ENEMY_TREANT_ATTACK,
          ENEMY_TREANT_DEFENSE_PERCENT, { 1, 0, 0, 0, 0 } }
    },
    /* 魔王城(使うのは最初の CASTLE_ENEMY_COUNT 体だけ。3体目は空き) */
    {
        { "魔王の兵", ENEMY_SOLDIER_HP, ENEMY_SOLDIER_MP, ENEMY_SOLDIER_ATTACK,
          ENEMY_SOLDIER_DEFENSE_PERCENT, { 0, 0, 0, 0, 0 } },
        { "暗黒騎士", ENEMY_DARK_KNIGHT_HP, ENEMY_DARK_KNIGHT_MP, ENEMY_DARK_KNIGHT_ATTACK,
          ENEMY_DARK_KNIGHT_DEFENSE_PERCENT, { 0, 0, 1, 0, 0 } },
        { "(空き)", 0, 0, 0, 0, { 0, 0, 0, 0, 0 } }
    }
};

/* フィールドごとに実際に使う敵の数。並び順は FieldType と同じ */
static const int ENEMY_COUNT_IN_FIELD[FIELD_COUNT] = {
    ENEMIES_PER_FIELD,
    ENEMIES_PER_FIELD,
    CASTLE_ENEMY_COUNT
};

/* 魔王のデータ */
static const EnemyData BOSS_DATA = {
    "魔王", ENEMY_DEMON_KING_HP, ENEMY_DEMON_KING_MP, ENEMY_DEMON_KING_ATTACK,
    ENEMY_DEMON_KING_DEFENSE_PERCENT, { 1, 1, 0, 0, 0 }
};

/* 敵をランダムに選ぶ(詳細は C_field.h) */
int enemy_pick(FieldType field)
{
    return rand() % ENEMY_COUNT_IN_FIELD[field];
}

/* 敵を作る(詳細は C_field.h) */
void enemy_create(Character* enemy, FieldType field, int index, int is_boss)
{
    const EnemyData* data;
    int i;

    /* 使うデータを決める */
    if (is_boss == 1) {
        data = &BOSS_DATA;
    } else {
        data = &ENEMY_TABLE[field][index];
    }

    /* 全項目を0にして名前を入れる(JOB_ENEMY なので職業のステータスは入らない) */
    character_init(enemy, data->name, JOB_ENEMY);

    /* 表の値をコピーする */
    enemy->max_hp          = data->hp;
    enemy->hp              = data->hp;
    enemy->max_mp          = data->mp;
    enemy->mp              = data->mp;
    enemy->attack          = data->attack;
    enemy->defense_percent = data->defense_percent;
    enemy->dodge_percent   = ENEMY_DODGE_PERCENT;
    for (i = 0; i < MAGIC_COUNT; i++) {
        enemy->known_magic[i] = data->known_magic[i];
    }
}

/* ==================== イベント ==================== */

/* イベントを抽選する(詳細は C_field.h) */
EventType event_roll(void)
{
    int total;
    int r;

    /* 0〜合計-1 の乱数がどの範囲に入ったかで決める */
    total = EVENT_TREASURE_WEIGHT + EVENT_TRAP_WEIGHT + EVENT_SPRING_WEIGHT;
    r = rand() % total;
    if (r < EVENT_TREASURE_WEIGHT) {
        return EVENT_TREASURE;
    }
    if (r < EVENT_TREASURE_WEIGHT + EVENT_TRAP_WEIGHT) {
        return EVENT_TRAP;
    }
    return EVENT_SPRING;
}

/* イベントの効果を適用する(詳細は C_field.h) */
void event_apply(Game* g, EventType type)
{
    Character* p = &g->player;
    int damage;
    int hp_amount;
    int mp_amount;

    switch (type) {
    case EVENT_TREASURE:
        printf("宝箱を見つけた!\n");
        if (item_add(g->items, ITEM_GOLDEN_APPLE) == 1) {
            printf("%sを手に入れた!(所持 %d)\n", item_name(ITEM_GOLDEN_APPLE),
                   g->items[ITEM_GOLDEN_APPLE]);
        } else {
            printf("%sが入っていたが、これ以上持てない。\n", item_name(ITEM_GOLDEN_APPLE));
        }
        break;

    case EVENT_TRAP:
        printf("落とし穴に落ちた!\n");
        /* イベントでは死なないように、HPが EVENT_TRAP_HP_MIN より下がらない量にする */
        damage = EVENT_TRAP_DAMAGE;
        if (p->hp - damage < EVENT_TRAP_HP_MIN) {
            damage = p->hp - EVENT_TRAP_HP_MIN;
        }
        damage = character_take_damage(p, damage);
        printf("%sは %d のダメージを受けた。\n", p->name, damage);
        break;

    case EVENT_SPRING:
        printf("きれいな泉を見つけた。\n");
        hp_amount = character_heal_hp(p, EVENT_SPRING_HP);
        /* MPも最大値を超えないように回復する */
        mp_amount = EVENT_SPRING_MP;
        if (p->mp + mp_amount > p->max_mp) {
            mp_amount = p->max_mp - p->mp;
        }
        p->mp = p->mp + mp_amount;
        printf("HPが %d、MPが %d 回復した。\n", hp_amount, mp_amount);
        break;

    default:
        printf("何も起きなかった。\n");
        break;
    }
}
