# RPG戦闘ゲームの Makefile
#   make       … 実行ファイル rpg を作る
#   make clean … 作ったファイルを消す
#   make test  … tests/ の入力ファイルで動作確認する

# コンパイラとオプション
CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude

# 作る実行ファイルの名前
TARGET = rpg

# .o ファイルの一覧(.c ファイル1つにつき1つ)
OBJS = C_main.o \
       src/A_character.o \
       src/A_ui.o \
       src/A_battle.o \
       src/B_setting.o \
       src/B_status.o \
       src/B_magic.o \
       src/B_item.o \
       src/C_field.o \
       src/C_game.o

# ヘッダの一覧(ヘッダを書き換えたら全部作り直す)
HEADERS = include/A_common.h include/A_character.h include/A_ui.h include/A_battle.h \
          include/B_setting.h include/B_status.h include/B_magic.h include/B_item.h \
          include/C_field.h include/C_game.h

# .o をまとめて実行ファイルを作る(リンク)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# .c から .o を作る(コンパイル)。$< は .c、$@ は .o のこと
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# 動作確認(入力ファイルを流し込んで、最後の数行を表示する)
test: $(TARGET)
	./$(TARGET) 42 < tests/hero_clear.txt    | tail -n 4
	./$(TARGET) 42 < tests/witch_rules.txt   | tail -n 4
	./$(TARGET) 42 < tests/invalid_input.txt | tail -n 4
	./$(TARGET) 42 < tests/gameover.txt      | tail -n 4

# 作ったファイルを消す
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: clean test
