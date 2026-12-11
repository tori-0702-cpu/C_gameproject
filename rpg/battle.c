/*
 * battle.c  ―― 戦闘1回分(担当: A)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・関数に構造体を渡すと「コピー」が渡ります。関数の中で hero.hp を減らしても、
 *   呼んだ側の hero は変わりません。だからこのファイルでは、
 *   「変えた結果を return で返し、呼んだ側で  x = 関数(x);  と代入し直す」
 *   という書き方で統一しています。ポインタは使いません。
 * ・BattleState は、戦闘中に変わるもの(勇者・敵・回復の残り回数など)を
 *   1つにまとめた構造体です。関数は1つの値しか return できないので、
 *   いくつも変わるものは構造体にまとめて返します。
 *   この型は battle.c の中だけで使うので、rpg.h には書いていません。
 * ・乱数: rand() % 100 は 0〜99 のどれか。 rand() % 100 < 10 なら 10% の確率です。
 *
 * 流れは仕様書の「1ターンの流れ」の図と同じです。
 */
#include <stdlib.h>
#include "rpg.h"

/* 戦闘中に変わるものをまとめた構造体(battle.c の中だけで使う) */
typedef struct {
    Character hero;          /* 勇者 */
    Character enemy;         /* 敵 */
    int       heals_left;    /* 「2:回復」をあと何回使えるか */
    int       damage_dealt;  /* 勇者が与えたダメージの合計 */
    bool      defending;     /* true なら勇者はこのターン防御中 */
    bool      escaped;       /* true なら逃げるのに成功した */
} BattleState;

/* ---------------------------------------------------------------
 * 計算の部品
 * --------------------------------------------------------------- */

/*
 * calc_damage: 攻撃が与えるダメージを計算する
 * 受け取るもの: attack 攻撃する側の攻撃力 / defense 攻撃を受ける側の防御力
 * 返すもの:     ダメージの大きさ(0以上の整数)
 * 変えるもの:   なし
 *
 * 式: 攻撃力 − 防御力 + 乱数(−2〜+2)。0未満なら0にする。
 */
static int calc_damage(int attack, int defense)
{
    int random_part = rand() % 5 - 2;   /* rand() % 5 は 0〜4、2を引いて −2〜2 */
    int damage = attack - defense + random_part;

    if (damage < 0) {
        damage = 0;
    }
    return damage;
}

/*
 * is_critical: クリティカル(会心の一撃)が出たかを決める
 * 受け取るもの: なし
 * 返すもの:     CRITICAL_RATE % の確率で true、それ以外は false
 * 変えるもの:   なし
 */
static bool is_critical(void)
{
    return rand() % 100 < CRITICAL_RATE;
}

/*
 * take_damage: キャラクターのHPをダメージの分だけ減らす
 * 受け取るもの: target ダメージを受けるキャラ / damage ダメージ
 * 返すもの:     HPを減らした target(HPは0より下にしない)
 * 変えるもの:   なし
 */
static Character take_damage(Character target, int damage)
{
    target.hp = target.hp - damage;
    if (target.hp < 0) {
        target.hp = 0;
    }
    return target;
}

/*
 * heal: キャラクターのHPを回復する
 * 受け取るもの: target 回復するキャラ / amount 回復量
 * 返すもの:     HPを増やした target(max_hp を超えない)
 * 変えるもの:   なし
 */
static Character heal(Character target, int amount)
{
    target.hp = target.hp + amount;
    if (target.hp > target.max_hp) {
        target.hp = target.max_hp;
    }
    return target;
}

/*
 * can_use_any_skill: 今のSPで使えるスキルが1つでもあるか調べる
 * 受け取るもの: hero 勇者
 * 返すもの:     使えるスキルがあれば true、なければ false
 * 変えるもの:   なし
 */
static bool can_use_any_skill(Character hero)
{
    int i;
    for (i = 0; i < SKILLS_PER_JOB; i++) {
        if (hero.sp >= job_get_skill(hero.job, i).sp_cost) {
            return true;
        }
    }
    return false;
}

/* ---------------------------------------------------------------
 * 入力を受け取る部品
 * --------------------------------------------------------------- */

/*
 * choose_command: 勇者のコマンドを選んでもらう
 * 受け取るもの: state 今の戦闘の状態(回復の残り回数とSPを見る)
 * 返すもの:     選ばれたコマンド(CMD_ATTACK 〜 CMD_SKILL)。使えないものは選び直し
 * 変えるもの:   なし(画面表示と入力は view に頼む)
 */
static int choose_command(BattleState state)
{
    int command;

    while (true) {
        view_show_command_menu(state.heals_left);
        command = input_ask_number(CMD_ATTACK, CMD_SKILL);

        if (command == CMD_HEAL && state.heals_left <= 0) {
            view_show_no_heals_left();
        } else if (command == CMD_SKILL && !can_use_any_skill(state.hero)) {
            view_show_not_enough_sp();
        } else {
            return command;
        }
    }
}

/*
 * choose_skill: 使うスキルを選んでもらう
 * 受け取るもの: hero 勇者(職業とSPを見る)
 * 返すもの:     スキルの番号(0 〜 SKILLS_PER_JOB-1)。SPが足りないものは選び直し
 * 変えるもの:   なし
 */
static int choose_skill(Character hero)
{
    int i;
    int index;
    Skill skill;

    for (i = 0; i < SKILLS_PER_JOB; i++) {
        view_show_skill_option(i + 1, job_get_skill(hero.job, i), hero.sp);
    }
    while (true) {
        index = input_ask_number(1, SKILLS_PER_JOB) - 1;  /* 画面は1から、配列は0から */
        skill = job_get_skill(hero.job, index);
        if (hero.sp >= skill.sp_cost) {
            return index;
        }
        view_show_not_enough_sp();
    }
}

/* ---------------------------------------------------------------
 * 行動の部品(どれも BattleState を受け取り、変えた後の BattleState を返す)
 * --------------------------------------------------------------- */

/*
 * hero_hits: 勇者が敵を攻撃する
 * 受け取るもの: state 今の状態 / bonus 攻撃力に足す値(通常攻撃は0、スキルは power)
 * 返すもの:     敵のHPと与ダメージ合計を更新した state
 * 変えるもの:   なし
 */
static BattleState hero_hits(BattleState state, int bonus)
{
    bool critical = is_critical();
    int damage = calc_damage(state.hero.attack + bonus, state.enemy.defense);

    if (critical) {
        damage = damage * 2;
    }
    state.enemy = take_damage(state.enemy, damage);
    state.damage_dealt = state.damage_dealt + damage;
    view_show_attack(state.hero, state.enemy, damage, critical);
    return state;
}

/*
 * hero_heals: 勇者が回復する
 * 受け取るもの: state 今の状態 / amount 回復量
 * 返すもの:     勇者のHPを回復した state
 * 変えるもの:   なし
 */
static BattleState hero_heals(BattleState state, int amount)
{
    int hp_before = state.hero.hp;

    state.hero = heal(state.hero, amount);
    /* 上限で止まった場合もあるので、実際に増えた分を表示する */
    view_show_heal(state.hero, state.hero.hp - hp_before);
    return state;
}

/*
 * use_skill: 勇者がスキルを使う
 * 受け取るもの: state 今の状態 / index 使うスキルの番号
 * 返すもの:     SPを減らし、スキルの効果を反映した state
 * 変えるもの:   なし
 */
static BattleState use_skill(BattleState state, int index)
{
    Skill skill = job_get_skill(state.hero.job, index);

    state.hero.sp = state.hero.sp - skill.sp_cost;
    view_show_skill_use(state.hero, skill);

    switch (skill.effect) {
    case SKILL_ATTACK:
        state = hero_hits(state, skill.power);
        break;
    case SKILL_HEAL:
        state = hero_heals(state, skill.power);
        break;
    case SKILL_ESCAPE:
        state.escaped = rand() % 100 < ESCAPE_RATE;
        view_show_escape(state.escaped);
        break;
    }
    return state;
}

/*
 * hero_turn: 勇者の番(コマンドを選んで行動する)
 * 受け取るもの: state 今の状態
 * 返すもの:     勇者が行動した後の state
 * 変えるもの:   なし
 */
static BattleState hero_turn(BattleState state)
{
    int command = choose_command(state);

    state.defending = false;   /* 防御はそのターンだけ有効なので、毎ターン元に戻す */

    switch (command) {
    case CMD_ATTACK:
        state = hero_hits(state, 0);
        break;
    case CMD_HEAL:
        state = hero_heals(state, rand() % 6 + 5);   /* 5〜10 回復 */
        state.heals_left = state.heals_left - 1;
        break;
    case CMD_DEFEND:
        state.defending = true;
        view_show_defend(state.hero);
        break;
    case CMD_SKILL:
        state = use_skill(state, choose_skill(state.hero));
        break;
    }
    return state;
}

/*
 * enemy_turn: 敵の番(毎ターン通常攻撃する)
 * 受け取るもの: state 今の状態
 * 返すもの:     勇者のHPを減らした state
 * 変えるもの:   なし
 */
static BattleState enemy_turn(BattleState state)
{
    int damage = calc_damage(state.enemy.attack, state.hero.defense);

    if (state.defending) {
        damage = damage / 2;   /* 整数どうしの割り算なので、小数は切り捨て */
    }
    state.hero = take_damage(state.hero, damage);
    view_show_attack(state.enemy, state.hero, damage, false);
    return state;
}

/* ---------------------------------------------------------------
 * 公開関数(rpg.h に書いてある窓口)
 * --------------------------------------------------------------- */

/*
 * battle_run: 戦闘を1回、決着がつくまで進める
 * 受け取るもの: hero 戦う前の勇者 / enemy 戦う相手 / stage 何戦目か(表示用)
 * 返すもの:     戦闘の結果(勝ち負けと、戦った後の勇者)
 * 変えるもの:   なし(表示は view に頼む)
 */
BattleResult battle_run(Character hero, Character enemy, int stage)
{
    BattleState   state;
    BattleResult  result;
    BattleOutcome outcome;
    int           turn = 1;

    state.hero         = hero;
    state.enemy        = enemy;
    state.heals_left   = HEALS_PER_BATTLE;
    state.damage_dealt = 0;
    state.defending    = false;
    state.escaped      = false;

    view_show_battle_start(stage, enemy);

    /* 決着がつくと break でループを抜ける(勇者 → 敵 の順に交互に行動) */
    while (true) {
        view_show_status(turn, state.hero, state.enemy);

        state = hero_turn(state);
        if (state.enemy.hp <= 0) {
            outcome = OUTCOME_WIN;     /* 敵を倒したら、敵は攻撃してこない */
            break;
        }
        if (state.escaped) {
            outcome = OUTCOME_ESCAPE;
            break;
        }

        state = enemy_turn(state);
        if (state.hero.hp <= 0) {
            outcome = OUTCOME_LOSE;
            break;
        }

        turn++;
    }

    result.outcome      = outcome;
    result.hero         = state.hero;
    result.turns        = turn;
    result.damage_dealt = state.damage_dealt;
    return result;
}
