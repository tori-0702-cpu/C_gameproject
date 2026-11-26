/*
 * A_common.h
 * 全員が使う土台。前半は数値(マジックナンバー禁止のため、すべてここにまとめる)、
 * 後半は列挙型(番号に名前を付けたもの)。
 * 数値は暫定。調整するときは前半だけを書き換える。
 * 担当: 担当A
 */
#ifndef COMMON_H
#define COMMON_H

/* ==================== 前半: ゲームで使う数値 ==================== */

/* ===== B-1 共通・入力・計算 ===== */
#define NAME_MAX_LEN               32  /* 名前の配列サイズ(終端の '\0' を含むバイト数) */
#define INPUT_BUF_SIZE             64  /* 入力1行を読み込むバッファのサイズ */
#define INPUT_NUMBER_BASE          10  /* strtol で数を読むときの基数(10進数) */
#define PERCENT_MAX               100  /* すべての%計算の分母。確率判定は rand() % PERCENT_MAX */
#define DEFENSE_CAP_PERCENT        90  /* 軽減率の上限(%) */
#define DEFEND_MULTIPLIER           2  /* 防御コマンド中の軽減率の倍率 */
#define DAMAGE_MIN                  1  /* 最低ダメージ(回避されたときを除く) */
#define DAMAGE_BLUR_PERCENT        10  /* 物理ダメージの乱数幅(±%) */
#define FIRST_TURN_PLAYER_PERCENT  50  /* プレイヤーが先攻になる確率(%) */
#define ACTION_MENU_MAX             5  /* 行動メニューに並ぶ行動の最大数 */
#define MENU_BACK_NUMBER            0  /* サブメニューで「戻る」を表す番号 */

/* メニューの番号 */
#define TITLE_MENU_START            1  /* タイトル: はじめる */
#define TITLE_MENU_QUIT             2  /* タイトル: やめる */
#define FIELD_MENU_EXPLORE          1  /* フィールド: 探索する */
#define FIELD_MENU_ITEM             2  /* フィールド: アイテムを使う */
#define FIELD_MENU_NEXT             3  /* フィールド: 次の場所へ進む / 魔王に挑む */

/* 名前の切り捨てで、日本語(UTF-8)の文字を途中で切らないための値 */
#define UTF8_ASCII_MAX           0x7F  /* これ以下のバイトは1バイト文字(英数字など) */
#define UTF8_LEAD_MIN            0xC0  /* これ以上のバイトは多バイト文字の先頭バイト */

/* ===== B-2 職業の初期ステータス ===== */
#define HERO_HP                   100  /* 勇者の最大HP */
#define HERO_MP                    20  /* 勇者の最大MP */
#define HERO_ATTACK                20  /* 勇者の攻撃力 */
#define HERO_DEFENSE_PERCENT       20  /* 勇者の防御力(%) */
#define HERO_DODGE_PERCENT          0  /* 勇者の回避率(%) */

#define WITCH_HP                   80  /* 魔女の最大HP */
#define WITCH_MP                  100  /* 魔女の最大MP */
#define WITCH_ATTACK                6  /* 魔女の攻撃力 */
#define WITCH_DEFENSE_PERCENT       5  /* 魔女の防御力(%) */
#define WITCH_DODGE_PERCENT         0  /* 魔女の回避率(%) */

#define TANK_HP                   150  /* タンクの最大HP */
#define TANK_MP                     0  /* タンクの最大MP(魔法は使えない) */
#define TANK_ATTACK                12  /* タンクの攻撃力 */
#define TANK_DEFENSE_PERCENT       40  /* タンクの防御力(%) */
#define TANK_DODGE_PERCENT          0  /* タンクの回避率(%) */

#define POISONER_HP                60  /* 毒使いの最大HP */
#define POISONER_MP                30  /* 毒使いの最大MP */
#define POISONER_ATTACK            12  /* 毒使いの攻撃力 */
#define POISONER_DEFENSE_PERCENT    5  /* 毒使いの防御力(%) */
#define POISONER_DODGE_PERCENT     30  /* 毒使いの回避率(%) */

/* ===== B-3 職業の固有ルール ===== */
#define WITCH_HEAL_MAX_COUNT        3  /* 魔女の回復魔法の回数(ゲーム全体) */
#define WITCH_MP_AFTER_PHYSICAL     0  /* 魔女が物理攻撃した直後のMP */
#define POISONER_POISON_MULTIPLIER  3  /* 毒使いが付ける毒のダメージ倍率 */

/* ===== B-4 魔法 ===== */
#define MAGIC_FIRE_COST             8  /* 炎の消費MP */
#define MAGIC_FIRE_POWER           30  /* 炎の基礎ダメージ(防御%で軽減される) */
#define MAGIC_POISON_COST           8  /* 毒の消費MP */
#define MAGIC_CONFUSION_COST        8  /* 混乱の消費MP */
#define MAGIC_BUFF_COST            12  /* バフの消費MP */
#define MAGIC_BUFF_ATTACK_PERCENT  50  /* バフ中の物理攻撃力の上昇率(%) */
#define MAGIC_BUFF_TURNS            3  /* バフの持続ターン */
#define MAGIC_HEAL_COST            15  /* 回復の消費MP */
#define MAGIC_HEAL_AMOUNT          50  /* 回復量 */

/* ===== B-5 状態異常 ===== */
#define STATUS_POISON_DAMAGE        8  /* 毒の1ターンのダメージ(毒使いが付けたときは倍率がかかる) */
#define STATUS_POISON_TURNS         4  /* 毒の持続ターン */
#define STATUS_CONFUSION_TURNS      3  /* 混乱の持続ターン */

/* ===== B-6 アイテム ===== */
#define ITEM_GOLDEN_APPLE_HEAL     40  /* 金りんごの回復量 */
#define ITEM_MAX_STOCK              5  /* 1種類あたりの所持上限 */
#define ITEM_GAIN_ON_BATTLE_START   1  /* 戦闘開始時に入手する個数 */

/* ===== B-7 難易度 ===== */
#define ENEMY_HP_PERCENT_EASY      80  /* easy の敵HP補正(%) */
#define ENEMY_HP_PERCENT_NORMAL   100  /* normal の敵HP補正(%) */
#define ENEMY_HP_PERCENT_HARD     300  /* hard の敵HP補正(%)。敵の体力を大きく上げる */

/* ===== B-8 敵の行動 ===== */
#define ENEMY_WEIGHT_ATTACK        45  /* 敵が物理攻撃を選ぶ重み */
#define ENEMY_WEIGHT_MAGIC         35  /* 敵が魔法を選ぶ重み(使える魔法がなければ攻撃にする) */
#define ENEMY_WEIGHT_DEFEND        20  /* 敵が防御を選ぶ重み */

/* ===== B-9 フィールド・イベント ===== */
#define PLAIN_BATTLES_TO_CLEAR      2  /* 野原で「次へ」が出る勝利数 */
#define FOREST_BATTLES_TO_CLEAR     3  /* 森で「次へ」が出る勝利数 */
#define CASTLE_BATTLES_BEFORE_BOSS  2  /* 魔王城で「魔王に挑む」が出る勝利数 */
#define ENEMIES_PER_FIELD           3  /* フィールドごとの敵リストの長さ(配列のサイズ) */
#define CASTLE_ENEMY_COUNT          2  /* 魔王城の敵リストで実際に使う数(魔王の兵・暗黒騎士) */
#define RECOVER_AFTER_BATTLE_PERCENT 40 /* 戦闘勝利後、最大HPのこの%だけHPを回復 */
#define RECOVER_MP_AFTER_BATTLE_PERCENT 30 /* 戦闘勝利後、最大MPのこの%だけMPを回復 */
#define EVENT_RATE_PERCENT         25  /* 探索でイベントが起きる確率(%) */
#define EVENT_TREASURE_WEIGHT      30  /* 宝箱の抽選の重み */
#define EVENT_TRAP_WEIGHT          30  /* 落とし穴の抽選の重み */
#define EVENT_SPRING_WEIGHT        40  /* 泉の抽選の重み */
#define EVENT_TRAP_DAMAGE          15  /* 落とし穴のダメージ(防御・回避は無視) */
#define EVENT_TRAP_HP_MIN           1  /* 落とし穴で残るHPの最低値(イベントでは死なない) */
#define EVENT_SPRING_HP            30  /* 泉のHP回復量 */
#define EVENT_SPRING_MP            10  /* 泉のMP回復量 */

/* ===== B-10 敵のステータス(敵の回避率はすべて0) ===== */
#define ENEMY_DODGE_PERCENT         0  /* 敵の回避率(%) */

#define ENEMY_SLIME_HP             40  /* スライムの最大HP */
#define ENEMY_SLIME_MP              0  /* スライムの最大MP */
#define ENEMY_SLIME_ATTACK          8  /* スライムの攻撃力 */
#define ENEMY_SLIME_DEFENSE_PERCENT 0  /* スライムの防御力(%) */

#define ENEMY_GOBLIN_HP            55  /* ゴブリンの最大HP */
#define ENEMY_GOBLIN_MP             0  /* ゴブリンの最大MP */
#define ENEMY_GOBLIN_ATTACK        12  /* ゴブリンの攻撃力 */
#define ENEMY_GOBLIN_DEFENSE_PERCENT 10 /* ゴブリンの防御力(%) */

#define ENEMY_WILD_DOG_HP          45  /* 野犬の最大HP */
#define ENEMY_WILD_DOG_MP           0  /* 野犬の最大MP */
#define ENEMY_WILD_DOG_ATTACK      10  /* 野犬の攻撃力 */
#define ENEMY_WILD_DOG_DEFENSE_PERCENT 0 /* 野犬の防御力(%) */

#define ENEMY_WOLF_HP              70  /* オオカミの最大HP */
#define ENEMY_WOLF_MP               0  /* オオカミの最大MP */
#define ENEMY_WOLF_ATTACK          14  /* オオカミの攻撃力 */
#define ENEMY_WOLF_DEFENSE_PERCENT 10  /* オオカミの防御力(%) */

#define ENEMY_SPIDER_HP            55  /* 毒グモの最大HP */
#define ENEMY_SPIDER_MP            30  /* 毒グモの最大MP */
#define ENEMY_SPIDER_ATTACK        10  /* 毒グモの攻撃力 */
#define ENEMY_SPIDER_DEFENSE_PERCENT 5 /* 毒グモの防御力(%) */

#define ENEMY_TREANT_HP            80  /* 木の精霊の最大HP */
#define ENEMY_TREANT_MP            30  /* 木の精霊の最大MP */
#define ENEMY_TREANT_ATTACK        12  /* 木の精霊の攻撃力 */
#define ENEMY_TREANT_DEFENSE_PERCENT 20 /* 木の精霊の防御力(%) */

#define ENEMY_SOLDIER_HP          100  /* 魔王の兵の最大HP */
#define ENEMY_SOLDIER_MP            0  /* 魔王の兵の最大MP */
#define ENEMY_SOLDIER_ATTACK       18  /* 魔王の兵の攻撃力 */
#define ENEMY_SOLDIER_DEFENSE_PERCENT 25 /* 魔王の兵の防御力(%) */

#define ENEMY_DARK_KNIGHT_HP      120  /* 暗黒騎士の最大HP */
#define ENEMY_DARK_KNIGHT_MP       20  /* 暗黒騎士の最大MP */
#define ENEMY_DARK_KNIGHT_ATTACK   20  /* 暗黒騎士の攻撃力 */
#define ENEMY_DARK_KNIGHT_DEFENSE_PERCENT 35 /* 暗黒騎士の防御力(%) */

#define ENEMY_DEMON_KING_HP       180  /* 魔王の最大HP */
#define ENEMY_DEMON_KING_MP        60  /* 魔王の最大MP */
#define ENEMY_DEMON_KING_ATTACK    16  /* 魔王の攻撃力 */
#define ENEMY_DEMON_KING_DEFENSE_PERCENT 30 /* 魔王の防御力(%) */

/* ==================== 後半: 列挙型 ==================== */

/* ゲームの状態。game_run がこの値を見て処理を切り替える */
typedef enum {
    STATE_TITLE,     /* タイトル画面 */
    STATE_CREATE,    /* キャラクター作成 */
    STATE_FIELD,     /* フィールド(探索メニュー) */
    STATE_EVENT,     /* イベント発生 */
    STATE_BATTLE,    /* 戦闘 */
    STATE_CLEAR,     /* ゲームクリア */
    STATE_GAMEOVER,  /* ゲームオーバー */
    STATE_END        /* 終了(ループを抜ける) */
} GameStateType;

/* フィールドの種類 */
typedef enum {
    FIELD_PLAIN,     /* 始まりの野原 */
    FIELD_FOREST,    /* 森 */
    FIELD_CASTLE,    /* 魔王城 */
    FIELD_COUNT      /* フィールドの個数(配列のサイズに使う) */
} FieldType;

/* 職業の種類 */
typedef enum {
    JOB_HERO,        /* 勇者 */
    JOB_WITCH,       /* 魔女 */
    JOB_TANK,        /* タンク */
    JOB_POISONER,    /* 毒使い */
    JOB_COUNT,       /* プレイヤーが選べる職業の個数 */
    JOB_ENEMY        /* 敵用(プレイヤーは選べない) */
} JobType;

/* 難易度 */
typedef enum {
    DIFF_EASY,       /* easy */
    DIFF_NORMAL,     /* normal */
    DIFF_HARD,       /* hard */
    DIFF_COUNT       /* 難易度の個数 */
} Difficulty;

/* 状態異常の種類 */
typedef enum {
    STATUS_NONE,      /* なし */
    STATUS_POISON,    /* 毒: ターン終了時にダメージ */
    STATUS_CONFUSION  /* 混乱: 行動がランダムになる */
} StatusType;

/* 戦闘で選ぶ行動(番号は1から) */
typedef enum {
    ACT_ATTACK = 1,  /* 物理攻撃 */
    ACT_DEFEND,      /* 防御 */
    ACT_ITEM,        /* アイテム */
    ACT_MAGIC,       /* 魔法 */
    ACT_SKIP         /* スキップ(何も選べないときだけ) */
} ActionType;

/* 魔法の種類 */
typedef enum {
    MAGIC_FIRE,      /* 炎 */
    MAGIC_POISON,    /* 毒 */
    MAGIC_CONFUSION, /* 混乱 */
    MAGIC_BUFF,      /* バフ(攻撃力アップ) */
    MAGIC_HEAL,      /* 回復 */
    MAGIC_COUNT      /* 魔法の個数 */
} MagicType;

/* アイテムの種類 */
typedef enum {
    ITEM_GOLDEN_APPLE, /* 金りんご */
    ITEM_COUNT         /* アイテムの個数(「戻る」の印としても使う) */
} ItemType;

/* イベントの種類 */
typedef enum {
    EVENT_NONE,      /* なし */
    EVENT_TREASURE,  /* 宝箱 */
    EVENT_TRAP,      /* 落とし穴 */
    EVENT_SPRING,    /* 泉 */
    EVENT_COUNT      /* イベントの個数 */
} EventType;

#endif /* COMMON_H */
