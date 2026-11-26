/*
 * A_ui.c
 * 画面表示とキーボード入力。
 * 担当: 担当A
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A_ui.h"
#include "B_setting.h"
#include "B_status.h"

/*
 * 1行読み込む(このファイルの中だけで使う補助関数)
 * 受け取るデータ: buf(結果を入れる配列)、size(配列のサイズ)
 * 返すデータ    : 行が長すぎて切り捨てたら1、そうでなければ0
 * 入力が終わっていたら(EOF)、メッセージを出してプログラムを終了する。
 */
static int ui_read_line(char* buf, int size)
{
    char* newline;
    int ch;
    int cut = 0;

    /* 画面に出ていない文字を先に表示しておく */
    fflush(stdout);

    if (fgets(buf, size, stdin) == NULL) {
        printf("\n入力が終了しました\n");
        exit(0);
    }

    newline = strchr(buf, '\n');
    if (newline != NULL) {
        /* 改行を取り除く */
        *newline = '\0';
    } else {
        /* 改行がない = 行が長すぎた。残りの文字を改行まで読み捨てる */
        ch = getchar();
        while (ch != '\n' && ch != EOF) {
            cut = 1;
            ch = getchar();
        }
    }

    /* Windows の改行(\r\n)で作った入力ファイルにも対応する */
    newline = strchr(buf, '\r');
    if (newline != NULL) {
        *newline = '\0';
    }
    return cut;
}

/* 番号付きメニューを表示する(詳細は A_ui.h) */
void ui_print_menu(const char* items[], int count)
{
    int i;
    for (i = 0; i < count; i++) {
        printf("%d: %s  ", i + 1, items[i]);
    }
    printf("\n");
}

/* 範囲内の整数を入力させる(詳細は A_ui.h) */
int ui_input_number(int min, int max)
{
    char buf[INPUT_BUF_SIZE];
    char* end;
    long value;
    int cut;

    while (1) {
        printf("> ");
        cut = ui_read_line(buf, INPUT_BUF_SIZE);

        /* 空行は受け付けない */
        if (buf[0] == '\0') {
            printf("番号を入力してください(%d〜%d)\n", min, max);
            continue;
        }

        /* 文字列を数に変換する。end は変換が止まった位置 */
        value = strtol(buf, &end, INPUT_NUMBER_BASE);

        /* 数のうしろに余計な文字があったら(例: "1a")受け付けない */
        if (end == buf || *end != '\0' || cut == 1) {
            printf("数字で入力してください(%d〜%d)\n", min, max);
            continue;
        }

        /* 範囲外は受け付けない */
        if (value < min || value > max) {
            printf("%d〜%d の番号を入力してください\n", min, max);
            continue;
        }
        return (int)value;
    }
}

/* 名前を入力させる(詳細は A_ui.h) */
void ui_input_name(char* buf, int size)
{
    char line[INPUT_BUF_SIZE];
    int len;
    int cut;

    while (1) {
        printf("> ");
        cut = ui_read_line(line, INPUT_BUF_SIZE);
        if (line[0] != '\0') {
            break;
        }
        printf("名前を入力してください\n");
    }

    /* buf に入るだけコピーする */
    strncpy(buf, line, size - 1);
    buf[size - 1] = '\0';
    len = (int)strlen(buf);
    if ((int)strlen(line) > len) {
        cut = 1;
    }

    /*
     * 切り捨てたときは、最後の文字が日本語の途中で切れているかもしれない。
     * 最後が1バイト文字でなければ、その文字の先頭バイトまでまとめて削る。
     */
    if (cut == 1 && len > 0 && (unsigned char)buf[len - 1] > UTF8_ASCII_MAX) {
        while (len > 0 && (unsigned char)buf[len - 1] < UTF8_LEAD_MIN) {
            len--;
        }
        if (len > 0) {
            len--; /* 先頭バイトも削る */
        }
        buf[len] = '\0';
    }
    if (cut == 1) {
        printf("(長すぎるので「%s」にしました)\n", buf);
    }
}

/* ステータスを1行で表示する(詳細は A_ui.h) */
void ui_print_status(const Character* c)
{
    printf("%s [%s]  HP %d/%d  MP %d/%d  状態: %s",
           c->name, job_name(c->job), c->hp, c->max_hp, c->mp, c->max_mp,
           status_name(c->status));

    /* 状態異常があれば残りターンも出す */
    if (c->status != STATUS_NONE) {
        printf("(残り%d)", c->status_turns);
    }
    /* バフ中なら残りターンを出す */
    if (c->buff_turns > 0) {
        printf("  バフ(残り%d)", c->buff_turns);
    }
    printf("\n");
}

/* 区切り線を表示する(詳細は A_ui.h) */
void ui_print_line(void)
{
    printf("----------------------------------------\n");
}
