/*
 * A_battle.c
 * 戦闘の処理。
 * 担当: 担当A
 */
#include <stdio.h>
#include <stdlib.h>
#include "A_battle.h"
#include "A_ui.h"
#include "B_magic.h"
#include "B_item.h"
#include "B_status.h"
#include "C_field.h"
#include "B_setting.h"

/* 物理ダメージを計算する(詳細は A_battle.h) */
int battle_calc_damage(const Character* attacker, const Character* defender)
{
    int base;
    int blur;

    /* 1. 回避判定 */
    if (rand() % PERCENT_MAX < defender->dodge_percent) {
        return 0;
    }

    /* 2. 基礎ダメージ。バフ中は上乗せする */
    base = attacker->attack;
    if (attacker->buff_turns > 0) {
        base = base + base * MAGIC_BUFF_ATTACK_PERCENT / PERCENT_MAX;
    }

    /* ±DAMAGE_BLUR_PERCENT %の乱数をかける(blur は -10〜+10 のような値になる) */
    blur = rand() % (DAMAGE_BLUR_PERCENT + DAMAGE_BLUR_PERCENT + 1) - DAMAGE_BLUR_PERCENT;
    base = base * (PERCENT_MAX + blur) / PERCENT_MAX;

    /* 3〜4. 防御の軽減 */
    return character_reduce_damage(defender, base);
}

/* 選べる行動の一覧を作る(詳細は A_battle.h) */
int battle_build_action_menu(const Character* c, const int items[], ActionType out[])
{
    MagicType magics[MAGIC_COUNT];
    int count = 0;
    int has_item = 0;
    int i;

    /* 物理攻撃: 魔女はこの戦闘でまだ使っていないときだけ */
    if (c->job != JOB_WITCH || c->phys_used == 0) {
        out[count] = ACT_ATTACK;
        count++;
    }

    /* 防御: 常に選べる */
    out[count] = ACT_DEFEND;
    count++;

    /* アイテム: 1個以上持っているアイテムがあるとき */
    for (i = 0; i < ITEM_COUNT; i++) {
        if (items[i] > 0) {
            has_item = 1;
        }
    }
    if (has_item == 1) {
        out[count] = ACT_ITEM;
        count++;
    }

    /* 魔法: 使える魔法が1つ以上あるとき */
    if (magic_list_usable(c, magics) > 0) {
        out[count] = ACT_MAGIC;
        count++;
    }

    /* 安全装置: 何も選べなければスキップだけを出す */
    if (count == 0) {
        out[0] = ACT_SKIP;
        count = 1;
    }
    return count;
}

/*
 * 行動の名前を返す(このファイルの中だけで使う補助関数)
 * 受け取るデータ: action(行動)
 * 返すデータ    : 表示用の名前
 */
static const char* battle_action_name(ActionType action)
{
    switch (action) {
    case ACT_ATTACK: return "物理攻撃";
    case ACT_DEFEND: return "防御";
    case ACT_ITEM:   return "アイテム";
    case ACT_MAGIC:  return "魔法";
    case ACT_SKIP:   return "スキップ";
    default:         return "?";
    }
}

/*
 * 物理攻撃を実行して結果を表示する(補助関数)
 * 受け取るデータ: attacker(攻撃側)、defender(防御側。HPを書き換える)
 * 返すデータ    : なし
 */
static void battle_do_attack(Character* attacker, Character* defender)
{
    int damage;

    printf("%sの攻撃!\n", attacker->name);
    damage = battle_calc_damage(attacker, defender);
    if (damage == 0) {
        printf("%sはかわした!\n", defender->name);
    } else {
        damage = character_take_damage(defender, damage);
        printf("%sに %d のダメージ!\n", defender->name, damage);
    }

    /* 魔女の固有ルール: 物理攻撃は1戦闘に1回。使うとMPがなくなる */
    if (attacker->job == JOB_WITCH) {
        attacker->phys_used = 1;
        attacker->mp = WITCH_MP_AFTER_PHYSICAL;
        printf("%sは力を使い果たし、MPが %d になった。\n", attacker->name, attacker->mp);
    }
}

/*
 * 防御を実行して表示する(補助関数)
 * 受け取るデータ: c(防御するキャラクター。is_defending を書き換える)
 * 返すデータ    : なし
 */
static void battle_do_defend(Character* c)
{
    c->is_defending = 1;
    printf("%sは身を守っている。\n", c->name);
}

/*
 * 魔法を実行して結果を表示する(補助関数)
 * 受け取るデータ: user(使う人)、target(相手)、magic(魔法の種類)
 * 返すデータ    : なし
 */
static void battle_do_magic(Character* user, Character* target, MagicType magic)
{
    int amount;

    printf("%sは%sの魔法を唱えた!\n", user->name, magic_name(magic));
    amount = magic_cast(user, target, magic);

    /* 魔法ごとに結果を表示する */
    switch (magic) {
    case MAGIC_FIRE:
        if (amount == 0) {
            printf("%sはかわした!\n", target->name);
        } else {
            printf("%sに %d のダメージ!\n", target->name, amount);
        }
        break;
    case MAGIC_POISON:
        printf("%sは毒にかかった!(1ターン %d ダメージ)\n", target->name, target->poison_damage);
        break;
    case MAGIC_CONFUSION:
        printf("%sは混乱した!\n", target->name);
        break;
    case MAGIC_BUFF:
        printf("%sの攻撃力が上がった!(%dターン)\n", user->name, user->buff_turns);
        break;
    case MAGIC_HEAL:
        printf("%sのHPが %d 回復した!", user->name, amount);
        if (user->job == JOB_WITCH) {
            printf("(回復の残り回数 %d)", user->heal_left);
        }
        printf("\n");
        break;
    default:
        break;
    }
}

/*
 * アイテムを使って結果を表示する(補助関数)
 * 受け取るデータ: c(使う人)、items(所持数の配列)、type(アイテムの種類)
 * 返すデータ    : なし
 */
static void battle_do_item(Character* c, int items[], ItemType type)
{
    int amount;

    printf("%sは%sを使った!\n", c->name, item_name(type));
    amount = item_use(c, items, type);
    printf("%sのHPが %d 回復した!\n", c->name, amount);
}

/*
 * 魔法メニューを出して選ばせる(補助関数)
 * 受け取るデータ: user(使う人)
 * 返すデータ    : 選んだ魔法の種類。「戻る」なら MAGIC_COUNT
 */
static MagicType battle_choose_magic(const Character* user)
{
    MagicType list[MAGIC_COUNT];
    int count;
    int i;
    int choice;

    count = magic_list_usable(user, list);
    printf("どの魔法を使う?\n");
    for (i = 0; i < count; i++) {
        printf("%d: %s(MP%d)  ", i + 1, magic_name(list[i]), magic_cost(list[i]));
    }
    printf("%d: 戻る\n", MENU_BACK_NUMBER);

    choice = ui_input_number(MENU_BACK_NUMBER, count);
    if (choice == MENU_BACK_NUMBER) {
        return MAGIC_COUNT;
    }
    return list[choice - 1];
}

/* プレイヤーの行動(詳細は A_battle.h) */
void battle_player_turn(Game* g)
{
    ActionType actions[ACTION_MENU_MAX];
    const char* labels[ACTION_MENU_MAX];
    MagicType magics[MAGIC_COUNT];
    ItemType item_list[ITEM_COUNT];
    int count;
    int i;
    int item_count;
    ActionType action;
    MagicType magic = MAGIC_COUNT;
    ItemType item = ITEM_COUNT;

    count = battle_build_action_menu(&g->player, g->items, actions);

    if (g->player.status == STATUS_CONFUSION) {
        /* ===== 混乱中: 行動も種類もランダムに決める ===== */
        /*
         * 魔女は物理攻撃するとMPが0になり、その戦闘で戦えなくなる。
         * 混乱のせいでそうならないように、ほかの行動があれば物理攻撃は選ばない。
         * (物理攻撃は一覧の先頭 actions[0] に入っている)
         */
        if (g->player.job == JOB_WITCH && actions[0] == ACT_ATTACK && count > 1) {
            action = actions[1 + rand() % (count - 1)];
        } else {
            action = actions[rand() % count];
        }
        printf("%sは混乱している! 勝手に「%s」を選んだ!\n",
               g->player.name, battle_action_name(action));

        if (action == ACT_MAGIC) {
            magic = magics[rand() % magic_list_usable(&g->player, magics)];
        }
        if (action == ACT_ITEM) {
            /* 持っているアイテムの中から選ぶ */
            item_count = 0;
            for (i = 0; i < ITEM_COUNT; i++) {
                if (g->items[i] > 0) {
                    item_list[item_count] = (ItemType)i;
                    item_count++;
                }
            }
            item = item_list[rand() % item_count];
        }
    } else {
        /* ===== 通常: メニューを出して選ばせる。サブメニューで「戻る」ならやり直す ===== */
        for (i = 0; i < count; i++) {
            labels[i] = battle_action_name(actions[i]);
        }
        while (1) {
            printf("%sはどうする?\n", g->player.name);
            ui_print_menu(labels, count);
            action = actions[ui_input_number(1, count) - 1];

            if (action == ACT_MAGIC) {
                magic = battle_choose_magic(&g->player);
                if (magic == MAGIC_COUNT) {
                    continue; /* 戻る */
                }
            }
            if (action == ACT_ITEM) {
                item = item_menu(g->items);
                if (item == ITEM_COUNT) {
                    continue; /* 戻る */
                }
            }
            break;
        }
    }

    /* ===== 選んだ行動を実行する ===== */
    switch (action) {
    case ACT_ATTACK:
        battle_do_attack(&g->player, &g->enemy);
        break;
    case ACT_DEFEND:
        battle_do_defend(&g->player);
        break;
    case ACT_ITEM:
        battle_do_item(&g->player, g->items, item);
        break;
    case ACT_MAGIC:
        battle_do_magic(&g->player, &g->enemy, magic);
        break;
    case ACT_SKIP:
        printf("%sは何もできない…(スキップ)\n", g->player.name);
        break;
    default:
        break;
    }
}

/* 敵の行動(詳細は A_battle.h) */
void battle_enemy_turn(Game* g)
{
    /* 混乱中に等確率で選ぶ行動の候補 */
    const ActionType confused_choices[] = { ACT_ATTACK, ACT_DEFEND, ACT_MAGIC };
    int confused_count = (int)(sizeof(confused_choices) / sizeof(confused_choices[0]));
    MagicType magics[MAGIC_COUNT];
    int magic_count;
    int total;
    int r;
    ActionType action;

    /* ===== 行動を決める ===== */
    if (g->enemy.status == STATUS_CONFUSION) {
        action = confused_choices[rand() % confused_count];
        printf("%sは混乱している!\n", g->enemy.name);
    } else {
        /* 重み付きの抽選: 0〜合計-1 の乱数がどの範囲に入ったかで決める */
        total = ENEMY_WEIGHT_ATTACK + ENEMY_WEIGHT_MAGIC + ENEMY_WEIGHT_DEFEND;
        r = rand() % total;
        if (r < ENEMY_WEIGHT_ATTACK) {
            action = ACT_ATTACK;
        } else if (r < ENEMY_WEIGHT_ATTACK + ENEMY_WEIGHT_MAGIC) {
            action = ACT_MAGIC;
        } else {
            action = ACT_DEFEND;
        }
    }

    /* 魔法が選ばれても、使える魔法がなければ物理攻撃にする */
    magic_count = magic_list_usable(&g->enemy, magics);
    if (action == ACT_MAGIC && magic_count == 0) {
        action = ACT_ATTACK;
    }

    /* ===== 行動を実行する ===== */
    if (action == ACT_ATTACK) {
        battle_do_attack(&g->enemy, &g->player);
    } else if (action == ACT_MAGIC) {
        battle_do_magic(&g->enemy, &g->player, magics[rand() % magic_count]);
    } else {
        battle_do_defend(&g->enemy);
    }
}

/*
 * 1人分の行動を行う(補助関数)
 * 受け取るデータ: g(ゲーム全体)、is_player(1ならプレイヤー、0なら敵)
 * 返すデータ    : なし
 */
static void battle_act(Game* g, int is_player)
{
    printf("\n");
    if (is_player == 1) {
        /* 行動する直前に防御を解く */
        g->player.is_defending = 0;
        battle_player_turn(g);
    } else {
        g->enemy.is_defending = 0;
        battle_enemy_turn(g);
    }
}

/*
 * ターン終了時の状態異常の処理と表示(補助関数)
 * 受け取るデータ: c(処理するキャラクター)
 * 返すデータ    : なし
 */
static void battle_tick(Character* c)
{
    StatusType before = c->status;
    int damage;

    damage = status_tick(c);
    if (damage > 0) {
        printf("%sは毒で %d のダメージを受けた!\n", c->name, damage);
    }
    if (before != STATUS_NONE && c->status == STATUS_NONE) {
        printf("%sの%sが治った。\n", c->name, status_name(before));
    }
}

/* 1回の戦闘を行う(詳細は A_battle.h) */
int battle_run(Game* g)
{
    int player_first;
    ItemType item;
    int i;

    /* ===== 1. 敵を作り、難易度で補正する ===== */
    if (g->boss_ready == 1) {
        enemy_create(&g->enemy, g->field, 0, 1);
    } else {
        enemy_create(&g->enemy, g->field, enemy_pick(g->field), 0);
    }
    difficulty_apply_enemy(&g->enemy, g->difficulty);

    ui_print_line();
    if (g->boss_ready == 1) {
        printf("ついに%sが現れた!\n", g->enemy.name);
    } else {
        printf("%sが現れた!\n", g->enemy.name);
    }

    /* ===== 2. 戦闘ごとの状態をリセットする ===== */
    g->player.phys_used = 0;
    g->player.is_defending = 0;
    g->player.buff_turns = 0;
    g->turn = 1;

    /* ===== 3. 戦闘開始時にアイテムを入手する ===== */
    item = item_random();
    for (i = 0; i < ITEM_GAIN_ON_BATTLE_START; i++) {
        if (item_add(g->items, item) == 1) {
            printf("%sを手に入れた!(所持 %d)\n", item_name(item), g->items[item]);
        } else {
            printf("%sを見つけたが、これ以上持てない。\n", item_name(item));
        }
    }

    /* ===== 4. 先攻を決める ===== */
    player_first = 0;
    if (rand() % PERCENT_MAX < FIRST_TURN_PLAYER_PERCENT) {
        player_first = 1;
        printf("%sの先攻!\n", g->player.name);
    } else {
        printf("%sの先攻!\n", g->enemy.name);
    }

    /* ===== 5. どちらかが倒れるまでターンを繰り返す ===== */
    while (1) {
        printf("\n===== ターン %d =====\n", g->turn);
        ui_print_status(&g->player);
        ui_print_status(&g->enemy);

        /* 先攻の行動 */
        battle_act(g, player_first);

        /* 後攻の行動(先攻の行動で相手が倒れていなければ) */
        if (character_is_alive(&g->player) == 1 && character_is_alive(&g->enemy) == 1) {
            battle_act(g, 1 - player_first);
        }

        /* ターン終了時の処理(生きている側だけ) */
        if (character_is_alive(&g->player) == 1) {
            battle_tick(&g->player);
        }
        if (character_is_alive(&g->enemy) == 1) {
            battle_tick(&g->enemy);
        }

        /* どちらかが倒れたら終わり */
        if (character_is_alive(&g->player) == 0 || character_is_alive(&g->enemy) == 0) {
            break;
        }
        g->turn++;
    }

    /* ===== 6. 勝敗を表示する(プレイヤーが倒れていたら相打ちでも負け) ===== */
    printf("\n戦闘終了\n");
    if (character_is_alive(&g->player) == 0) {
        printf("%sの勝利!\n", g->enemy.name);
        return 0;
    }
    printf("%sの勝利!\n", g->player.name);
    return 1;
}
