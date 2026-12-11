/*
 * rpg.h  ―― 3人の「約束」を書いたファイル(担当: 全員)
 *
 * 【このファイルを読む前に知っておくこと】
 * ・.h(ヘッダファイル)は、他のファイルに「こういう型と関数がありますよ」と
 *   知らせるための窓口です。中身(処理)は .c に書きます。
 * ・各 .c の先頭で #include "rpg.h" と書くと、ここに書いた型や関数が使えます。
 * ・ここに書いていない関数は、他の人のファイルから呼んではいけません。
 *   (各 .c の中だけで使う関数には static を付けて、外から呼べなくしています)
 * ・このファイルを変えるときは、3人で相談してから変えます。
 */

/*
 * #ifndef 〜 #endif は「インクルードガード」です。
 * 同じヘッダが2回読み込まれても、型が2回定義されてエラーにならないようにする決まり文句です。
 */
#ifndef RPG_H
#define RPG_H

/*
 * bool 型(true / false)を使うための宣言。C99 から使えます。
 * 「はい・いいえ」の2つしかない値は int ではなく bool にすると、
 * 1 や 0 が「数」なのか「はい・いいえ」なのか迷わずに読めます。
 */
#include <stdbool.h>

/* ================================================================
 * 定数(#define)
 *   数値に名前を付けておくと、意味が分かり、変えるときも1か所で済みます。
 * ================================================================ */
#define NAME_LEN          32  /* 名前の文字列の長さ(日本語は1文字3バイトなので10文字ほど) */
#define STAGE_COUNT        3  /* 敵の数(3連戦) */
#define SKILLS_PER_JOB     2  /* 1つの職業が持つスキルの数 */
#define HEALS_PER_BATTLE   3  /* 「2:回復」を1回の戦闘で使える回数 */
#define CRITICAL_RATE     10  /* クリティカルが出る確率(%) */
#define ESCAPE_RATE       50  /* 逃げるスキルが成功する確率(%) */

/* ================================================================
 * 列挙型(enum)
 *   「決まった選択肢」に名前を付けた整数です。
 *   0 や 1 と書く代わりに JOB_WARRIOR と書けるので、読みやすくなります。
 * ================================================================ */

/* 職業。JOB_COUNT は職業の数(=3)で、for 文で全職業を回すときに使う */
typedef enum {
    JOB_NONE = -1,   /* 職業なし(敵に使う) */
    JOB_WARRIOR,     /* 0: 戦士 */
    JOB_MAGE,        /* 1: 魔法使い */
    JOB_PRIEST,      /* 2: 僧侶 */
    JOB_COUNT        /* 3: 職業の数 */
} JobId;

/* スキルの効果の種類 */
typedef enum {
    SKILL_ATTACK,    /* 攻撃: 攻撃力に power を足して攻撃する */
    SKILL_HEAL,      /* 回復: HP を power だけ回復する */
    SKILL_ESCAPE     /* 逃げる: ESCAPE_RATE % で戦闘から逃げる */
} SkillEffect;

/* 戦闘1回の結果 */
typedef enum {
    OUTCOME_WIN,     /* 勇者の勝ち */
    OUTCOME_LOSE,    /* 勇者の負け */
    OUTCOME_ESCAPE   /* 逃げた */
} BattleOutcome;

/* 勇者のコマンド。画面で入力する番号と同じ 1〜4 */
typedef enum {
    CMD_ATTACK = 1,  /* 1: 攻撃 */
    CMD_HEAL,        /* 2: 回復 */
    CMD_DEFEND,      /* 3: 防御 */
    CMD_SKILL        /* 4: スキル */
} Command;

/* ゲームの場面(フェーズ)。phase.c がこれを切り替えてゲームを進める */
typedef enum {
    PHASE_INPUT_SELECT, /* 操作方法(キーボード / コントローラー)を選ぶ。起動時だけ */
    PHASE_TITLE,       /* タイトル */
    PHASE_JOB_SELECT,  /* 職業選び */
    PHASE_BATTLE,      /* 戦闘 */
    PHASE_RESULT,      /* 戦闘の結果 */
    PHASE_ENDING,      /* エンディング */
    PHASE_QUIT         /* ゲームをやめる */
} Phase;

/* 入力のしかた。input.c が覚えておき、input_ask_number の読み方を切り替える */
typedef enum {
    INPUT_MODE_KEYBOARD,    /* キーボードで番号を打つ */
    INPUT_MODE_CONTROLLER   /* コントローラーの十字キーで選び、決定ボタンで決める */
} InputMode;

/* ================================================================
 * 構造体
 * ================================================================ */

/* キャラクター1人分。勇者も敵も同じ型で表す */
typedef struct {
    char  name[NAME_LEN]; /* 名前 */
    int   hp;             /* 今のHP。0以下で倒れる */
    int   max_hp;         /* HPの上限。回復してもこれを超えない */
    int   sp;             /* 今のSP(スキルを使うと減る)。敵は0 */
    int   max_sp;         /* SPの上限 */
    int   attack;         /* 攻撃力 */
    int   defense;        /* 防御力 */
    JobId job;            /* 職業。敵は JOB_NONE */
} Character;

/* スキル1つ分 */
typedef struct {
    char        name[NAME_LEN]; /* スキル名 */
    int         sp_cost;        /* 使うのに必要なSP */
    SkillEffect effect;         /* 効果の種類 */
    int         power;          /* 効果の強さ(攻撃なら攻撃力に足す値、回復なら回復量) */
} Skill;

/* 戦闘1回の結果。battle_run() がこれを返す */
typedef struct {
    BattleOutcome outcome;      /* 勝ち・負け・逃げた */
    Character     hero;         /* 戦闘が終わった後の勇者(HPやSPが減った状態) */
    int           turns;        /* かかったターン数 */
    int           damage_dealt; /* 勇者が与えたダメージの合計 */
} BattleResult;

/* ================================================================
 * job.c (担当: B)  職業・スキル・敵のデータ表
 *   どの関数も「表から1つ取り出して返す」だけで、何も変えません。
 * ================================================================ */

/* 受け取るもの: job 職業(JOB_WARRIOR など)
 * 返すもの:     その職業の初期ステータスの勇者(HPとSPは満タン)
 * 変えるもの:   なし */
Character job_create_hero(JobId job);

/* 受け取るもの: job 職業 / index 何番目のスキルか(0 か 1)
 * 返すもの:     スキル1つ分のデータ
 * 変えるもの:   なし */
Skill job_get_skill(JobId job, int index);

/* 受け取るもの: stage 何戦目か(0 スライム / 1 ゴブリン / 2 魔王)
 * 返すもの:     その敵の初期ステータス
 * 変えるもの:   なし */
Character job_create_enemy(int stage);

/* ================================================================
 * battle.c (担当: A)  戦闘1回分
 * ================================================================ */

/* 受け取るもの: hero 戦う前の勇者 / enemy 戦う相手 / stage 何戦目か(表示用)
 * 返すもの:     戦闘の結果(勝ち負けと、戦った後の勇者)
 * 変えるもの:   なし(画面への表示は view の関数に頼む) */
BattleResult battle_run(Character hero, Character enemy, int stage);

/* ================================================================
 * phase.c (担当: C)  場面の移り変わり
 * ================================================================ */

/* 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   ゲーム全体をタイトルからエンディングまで進める */
void phase_run(void);

/* ================================================================
 * input.c (担当: A)  キーボード・コントローラーからの入力
 *   scanf とコントローラーを読む Windows の関数を使ってよいのは input.c だけです。
 *   入力を待っている間の案内(「> 」など)も input.c が表示します。
 * ================================================================ */

/* 受け取るもの: min〜max 受け付ける番号の範囲
 * 返すもの:     入力された番号(範囲外や文字なら、もう一度聞き直す)
 * 変えるもの:   キーボードから1行読む。入力が終わっていたらゲームを終了する */
int  input_ask_number(int min, int max);

/* 受け取るもの: mode これからの入力のしかた
 * 返すもの:     なし
 * 変えるもの:   input_ask_number がキーボードとコントローラーのどちらから読むか */
void input_set_mode(InputMode mode);

/* 受け取るもの: なし
 * 返すもの:     コントローラー(1台目)がつながっていれば true
 * 変えるもの:   なし */
bool input_controller_connected(void);

/* 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   「決定ボタンにしたいボタンを押してください」と案内し、
 *               最初に押されたボタンを決定ボタンにする(十字キー・LT・RT は除く) */
void input_setup_confirm_button(void);

/* ================================================================
 * view.c (担当: A)  画面への表示
 *   ゲーム画面の表示(printf)は view.c にまとめます(入力中の案内だけは input.c)。
 *   どれも「画面に表示する」だけで何も返しません。
 * ================================================================ */

/* 受け取るもの: なし
 * 返すもの:     なし
 * 変えるもの:   画面の文字コードを UTF-8 にする(日本語が文字化けしないように)。最初に1回だけ呼ぶ */
void view_init(void);

void view_show_input_select(void);                            /* 1:キーボード 2:コントローラー */
void view_show_input_mode(InputMode mode);                    /* 「コントローラー入力に切り替えました」 */
void view_show_controller_not_found(void);                    /* コントローラーがつながっていないとき */
void view_show_title(void);
void view_show_job_option(int number, Character preview);     /* 職業選びの1行 */
void view_show_battle_start(int stage, Character enemy);      /* 「第1戦: スライムがあらわれた」 */
void view_show_status(int turn, Character hero, Character enemy);
void view_show_command_menu(int heals_left);                  /* 1:攻撃 2:回復 3:防御 4:スキル */
void view_show_skill_option(int number, Skill skill, int hero_sp);
void view_show_attack(Character attacker, Character target, int damage, bool critical);
void view_show_heal(Character who, int amount);
void view_show_defend(Character who);
void view_show_skill_use(Character who, Skill skill);         /* 「戦士は強打を使った!」 */
void view_show_escape(bool success);
void view_show_no_heals_left(void);                           /* 回復の回数を使い切ったとき */
void view_show_not_enough_sp(void);                           /* SPが足りないとき */
void view_show_battle_end(BattleResult result, Character enemy);
void view_show_rest(Character hero);                          /* 戦闘の合間の回復 */
void view_show_ending(BattleOutcome last);
void view_show_retry_menu(void);                              /* もう一度遊ぶか */

#endif /* RPG_H */
