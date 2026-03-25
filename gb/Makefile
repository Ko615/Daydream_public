# OSの判定
UNAME_S := $(shell uname -s)

# 環境変数の設定
ifeq ($(UNAME_S),Darwin)
	# macOS
	ifndef GBDK_HOME
	GBDK_HOME = include/gbdk
	endif

	ifndef RGBDS_HOME
	RGBDS_HOME = include/rgbds
	endif
else
	# Ubuntu/Linux
	ifndef DIR_HOME
	DIR_HOME = /mnt/c/gbdk/wsl
	endif

	ifndef GBDK_HOME
	GBDK_HOME = $(DIR_HOME)/gbdk
	endif

	ifndef RGBDS_HOME
	RGBDS_HOME = $(DIR_HOME)/rgbds
	endif
endif


# コンパイラ最適化フラグ（ROMサイズ削減のため）
# GBDKのlccはSDCCのラッパーなので、SDCCオプションは -Wf- プレフィックスで渡す
# --opt-code-size: コードサイズ最適化（ROMサイズ削減に最適）
# 注意: 値付きオプションは個別に指定する必要がある場合があります
OPT_FLAGS = -Wf--opt-code-size

CC = $(GBDK_HOME)/bin/lcc $(OPT_FLAGS) -Wa-l -Wl-m -Wl-j -Wl-yp0x143=0x80
SDAR = $(GBDK_HOME)/bin/sdar
RGBASM = $(RGBDS_HOME)/rgbasm

# ツールとフォルダ設定
TOOLS_DIR = ./tools
RGB2SDAS = python $(TOOLS_DIR)/rgb2sdas.py
RGB2SDASFLAGS = -b 0

# ビルドターゲット
TARGET = game.gb

# 中間ディレクトリ
OBJ_DIR = ./obj
BUILD_DIR = ./lib

# ライブラリ設定
LIB_NAME = hUGEDriver.lib
LIB_TARGET = $(BUILD_DIR)/$(LIB_NAME)
OBJS = $(OBJ_DIR)/hUGEDriver.o

# ソースコードとサンプルソング
SRC = main.c

# featuresディレクトリ内のソースファイルとヘッダーファイルを追加
FEATURES_SRC = $(wildcard features/*.c)
FEATURES_HDR = $(wildcard features/*.h)

# ターゲット定義
all: directories $(TARGET)

# 必要なディレクトリを作成
directories: $(OBJ_DIR) $(BUILD_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# アセンブリファイルをRGBDSでコンパイル
$(OBJ_DIR)/%.obj: ./%.asm
	$(RGBASM) -i.. -DGBDK -o$@ $<

# SDAS形式のオブジェクトファイルを生成
$(OBJ_DIR)/%.o: $(OBJ_DIR)/%.obj
	$(RGB2SDAS) $(RGB2SDASFLAGS) -o$@ $<

# hUGEDriverライブラリのビルド
$(LIB_TARGET): $(OBJS)
	$(SDAR) -ru $@ $^

# 最終的なGame Boy用ROMを生成
$(TARGET): $(LIB_TARGET) $(SRC) $(SONG_SRC) $(FEATURES_SRC)
	$(CC) $(LDFLAGS) -I./include -Wl-l$(LIB_TARGET) -o $@ $(SRC) $(SONG_SRC)

# クリーンアップ
clean:
	@# hUGEDriver 以外のオブジェクトファイルを削除
	ls $(OBJ_DIR)/*.o $(OBJ_DIR)/*.obj 2>/dev/null | grep -v "hUGEDriver" | xargs rm -f
	rm -f $(OBJ_DIR)/*.lst $(TARGET) *.map *.sym *.ihx *.cdb *.adb *.noi
