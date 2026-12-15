/*
 * view.c  ―― 画面への表示(担当: A)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・ゲーム画面の表示(printf)は、このファイルにまとめます。
 *   他のファイルは「何を表示したいか」を引数で渡し、表示はここに任せます。
 *   こうしておくと、画面の見た目を変えたいときに、このファイルだけ直せば済みます。
 *   (入力と、入力を待っている間の案内は input.c が受け持ちます)
 * ・このファイルの関数は、受け取った値を表示するだけで、ゲームのデータを変えません。
 *   (引数の構造体はコピーなので、ここで書き換えても呼んだ側には影響しません)
 * ・%s は文字列、%d は整数を表示する書式です。%3d のように数字を入れると、
 *   3けた分の幅をとって右にそろえます。
 */
#include <stdio.h>
#include <windows.h>  /* SetConsoleOutputCP */
#include "rpg.h"

/* ソースは UTF-8 で書いてあるが、Windows のコンソールは最初 Shift_JIS(932)のことが多い。
 * そのままだと日本語が文字化けするので、画面の文字コードを UTF-8(65001)に合わせる */
void view_init(void)
{
    SetConsoleOutputCP(CP_UTF8);
}

void view_show_input_select(void)
{
    printf("操作方法を選んでください(キーボードで番号を入力)\n");
    printf("  1: キーボード\n");
    printf("  2: コントローラー\n");
}

void view_show_input_mode(InputMode mode)
{
    switch (mode) {
    case INPUT_MODE_KEYBOARD:
        printf("キーボードで操作します。\n");
        break;
    case INPUT_MODE_CONTROLLER:
        printf("コントローラー入力に切り替えました。ここからはコントローラーで操作します。\n");
        break;
    }
}

void view_show_controller_not_found(void)
{
    printf("コントローラーが見つかりません。つないでから、もう一度選んでください。\n");
}

void view_show_title(void)
{
    printf("\n");
    printf("========================================\n");
    printf("                  RPG\n");
    printf("   スライム、ゴブリン、魔王を倒せ!\n");
    printf("========================================\n");
    printf("職業を選んでください\n");
}

/* number: 画面の番号 / preview: その職業の勇者(ステータスを見せるため) */
void view_show_job_option(int number, Character preview)
{
    printf("  %d: %s  HP %2d  SP %2d  攻撃 %2d  防御 %2d\n",
           number, preview.name, preview.max_hp, preview.max_sp,
           preview.attack, preview.defense);
}

/* stage は 0 から数えるので、表示するときは +1 する */
void view_show_battle_start(int stage, Character enemy)
{
    printf("\n----- 第%d戦: %s があらわれた! -----\n", stage + 1, enemy.name);
}

void view_show_status(int turn, Character hero, Character enemy)
{
    printf("\n[ターン %d]\n", turn);
    printf("  %s [HP: %3d/%3d] [SP: %2d/%2d]\n",
           hero.name, hero.hp, hero.max_hp, hero.sp, hero.max_sp);
    printf("  %s [HP: %3d/%3d]\n", enemy.name, enemy.hp, enemy.max_hp);
}

void view_show_command_menu(int heals_left)
{
    printf("どうする? 1:攻撃 2:回復(あと%d回) 3:防御 4:スキル\n", heals_left);
}

/* hero_sp がスキルの消費SPより少ないときは「SPが足りない」と添える */
void view_show_skill_option(int number, Skill skill, int hero_sp)
{
    printf("  %d: %s (SP %d)", number, skill.name, skill.sp_cost);
    if (hero_sp < skill.sp_cost) {
        printf("  ※SPが足りない");
    }
    printf("\n");
}

/* critical が true なら「会心の一撃」と表示する */
void view_show_attack(Character attacker, Character target, int damage, bool critical)
{
    printf("%sの攻撃!", attacker.name);
    if (critical) {
        printf(" 会心の一撃!!");
    }
    printf(" %s に %d のダメージ!\n", target.name, damage);
    if (target.hp <= 0) {
        printf("%s はたおれた!\n", target.name);
    }
}

void view_show_heal(Character who, int amount)
{
    printf("%s のHPが %d 回復した! [HP: %d/%d]\n", who.name, amount, who.hp, who.max_hp);
}

void view_show_defend(Character who)
{
    printf("%s は身を守っている。\n", who.name);
}

void view_show_skill_use(Character who, Skill skill)
{
    printf("%s は %s を使った!\n", who.name, skill.name);
}

/* success が true なら逃げられた */
void view_show_escape(bool success)
{
    if (success) {
        printf("うまく逃げ出した!\n");
    } else {
        printf("しかし、逃げられなかった!\n");
    }
}

void view_show_no_heals_left(void)
{
    printf("この戦闘では、もう回復できない!\n");
}

void view_show_not_enough_sp(void)
{
    printf("SPが足りない!\n");
}

void view_show_battle_end(BattleResult result, Character enemy)
{
    switch (result.outcome) {
    case OUTCOME_WIN:
        printf("\n★ %s に勝利! (%dターン / 与えたダメージ %d)\n",
               enemy.name, result.turns, result.damage_dealt);
        break;
    case OUTCOME_LOSE:
        printf("\n%s に負けてしまった…\n", enemy.name);
        break;
    case OUTCOME_ESCAPE:
        printf("\n%s から逃げ出した。\n", enemy.name);
        break;
    }
}

void view_show_rest(Character hero)
{
    printf("ひと休みした。 %s [HP: %d/%d] [SP: %d/%d]\n",
           hero.name, hero.hp, hero.max_hp, hero.sp, hero.max_sp);
}

void view_show_ending(BattleOutcome last)
{
    printf("\n========================================\n");
    switch (last) {
    case OUTCOME_WIN:
        printf("  魔王をたおした! GAME CLEAR\n");
        break;
    case OUTCOME_LOSE:
        printf("  GAME OVER\n");
        break;
    case OUTCOME_ESCAPE:
        printf("  勇者は村へ逃げ帰った… GAME OVER\n");
        break;
    }
    printf("========================================\n");
}

void view_show_retry_menu(void)
{
    printf("もう一度遊びますか? 1:はい 2:いいえ\n");
}
