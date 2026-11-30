# SkyVim 构建配置 -------------------------------------------------------------
# 首次执行 make 时自动下载 C 语言 grammar，之后直接复用本地源码。
# 使用 macOS 或 Linux 的 GNU Make，无须安装 Tree-sitter CLI。

# 编译器：默认使用 Clang，允许通过 make CC=gcc 或环境变量指定其他编译器。
ifeq ($(origin CC),default)
CC := clang
endif
PKG_CONFIG ?= pkg-config
GIT ?= git

# 默认只编译正式源码 skyvim.c，防止旧版本文件抢占构建目标。
SOURCE ?= skyvim.c
TARGET := skyvim
BUILD_DIR := build

# 固定 grammar 版本，避免上游更新导致语法查询规则或 ABI 不兼容。
GRAMMAR_URL := https://github.com/tree-sitter/tree-sitter-c.git
GRAMMAR_VERSION := v0.24.1
GRAMMAR_DIR := grammars/tree-sitter-c
PARSER_SRC := $(GRAMMAR_DIR)/src/parser.c

# 核心库通过 pkg-config 获取；使用延迟展开，执行 clean 时不查询依赖。
TS_CFLAGS = $(shell $(PKG_CONFIG) --cflags tree-sitter)
TS_LIBS = $(shell $(PKG_CONFIG) --libs tree-sitter)

# 编辑器主体和第三方解析器分别编译，避免每次修改主体都重编 grammar。
CFLAGS ?= -std=c17 -O2 -Wall -Wextra
PARSER_CFLAGS ?= -std=c11 -O2
EDITOR_OBJ := $(BUILD_DIR)/$(notdir $(SOURCE:.c=.o))
PARSER_OBJ := $(BUILD_DIR)/tree-sitter-c-parser.o
OBJECTS := $(EDITOR_OBJ) $(PARSER_OBJ)
CONFIG_STAMP := $(BUILD_DIR)/config.stamp

# macOS 原生电池接口需要链接系统框架；Linux 使用 sysfs，不需要额外框架。
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
PLATFORM_LIBS := -framework IOKit -framework CoreFoundation
else
PLATFORM_LIBS :=
endif

# 默认目标：构建编辑器。
.DEFAULT_GOAL := all
.PHONY: all check-deps clean distclean FORCE
all: $(TARGET)

# 检查核心库是否安装，并确保其支持 ABI 15 的 C grammar。
check-deps:
	@command -v $(PKG_CONFIG) >/dev/null 2>&1 || { echo '缺少 pkg-config，请先安装 pkgconf 或 pkg-config。' >&2; exit 1; }
	@$(PKG_CONFIG) --atleast-version=0.25.0 tree-sitter || { echo '需要 Tree-sitter 核心库 >= 0.25.0；macOS 可执行 brew install tree-sitter pkgconf。' >&2; exit 1; }

# 仅在 parser.c 不存在时下载；临时目录可避免下载失败留下不完整的 grammar。
# 已存在但不完整的目录不会被自动删除，防止误删用户文件。
$(PARSER_SRC): | check-deps
	@command -v $(GIT) >/dev/null 2>&1 || { echo '缺少 Git，请先安装 Git。' >&2; exit 1; }
	@mkdir -p "$(dir $(GRAMMAR_DIR))"
	@set -e; \
	if [ -e "$(GRAMMAR_DIR)" ]; then \
	    echo 'Grammar 目录已存在但缺少 parser.c，请检查该目录。' >&2; exit 1; \
	fi; \
	tmp=$$(mktemp -d "$(GRAMMAR_DIR).tmp.XXXXXX"); \
	trap 'rm -rf "$$tmp"' EXIT; \
	trap 'exit 1' HUP INT TERM; \
	echo '正在下载 Tree-sitter C Grammar $(GRAMMAR_VERSION)...'; \
	$(GIT) clone --depth 1 --branch "$(GRAMMAR_VERSION)" --single-branch "$(GRAMMAR_URL)" "$$tmp"; \
	test -f "$$tmp/src/parser.c"; \
	mv "$$tmp" "$(GRAMMAR_DIR)"

# 创建构建目录。
$(BUILD_DIR):
	@mkdir -p "$@"

# 构建配置发生变化时更新标记；内容未变时不修改时间戳，保留增量编译。
# SOURCE 切换后即使旧目标文件较早生成，也会重新编译和链接。
FORCE:
$(CONFIG_STAMP): FORCE | $(BUILD_DIR) check-deps
	@printf '%s\n' "$(SOURCE)" "$(CC)" "$(CPPFLAGS)" "$(CFLAGS)" "$(PARSER_CFLAGS)" "$(TS_CFLAGS)" "$(TS_LIBS)" "$(PLATFORM_LIBS)" "$(LDFLAGS)" "$(LDLIBS)" > "$@.tmp"
	@cmp -s "$@.tmp" "$@" && $(RM) "$@.tmp" || mv "$@.tmp" "$@"

# 编译编辑器主体，同时生成头文件依赖信息。
$(EDITOR_OBJ): $(SOURCE) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) -MMD -MP -c "$<" -o "$@"

# 编译上游生成的 C 解析器，不要求安装 tree-sitter CLI。
$(PARSER_OBJ): $(PARSER_SRC) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(GRAMMAR_DIR)/src" -MMD -MP -c "$<" -o "$@"

# 链接编辑器、C grammar、Tree-sitter 核心库及平台相关系统框架。
$(TARGET): $(OBJECTS) $(CONFIG_STAMP)
	$(CC) $(LDFLAGS) $(OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

# 删除编译产物，但保留已经下载的 grammar，便于离线重新编译。
clean:
	$(RM) -r "$(BUILD_DIR)" "$(TARGET)"

# 彻底清理：额外删除本地下载的 grammar，下次 make 时重新下载。
distclean: clean
	$(RM) -r "$(GRAMMAR_DIR)"

# 自动载入编译器生成的依赖文件；首次构建时这些文件不存在也不会报错。
-include $(OBJECTS:.o=.d)
