# SkyVim 构建配置 -------------------------------------------------------------
# 首次执行 make 时自动下载 C、NASM 和 Markdown grammar，之后直接复用本地源码。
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

# C grammar 固定版本；NASM 默认 main 分支，可指定标签或分支。
GRAMMAR_URL := https://github.com/tree-sitter/tree-sitter-c.git
GRAMMAR_VERSION := v0.24.1
GRAMMAR_DIR := grammars/tree-sitter-c
PARSER_SRC := $(GRAMMAR_DIR)/src/parser.c
NASM_GRAMMAR_URL := https://github.com/naclsn/tree-sitter-nasm.git
NASM_GRAMMAR_VERSION ?= main
NASM_GRAMMAR_DIR := grammars/tree-sitter-nasm
NASM_PARSER_SRC := $(NASM_GRAMMAR_DIR)/src/parser.c
MD_GRAMMAR_URL := https://github.com/tree-sitter-grammars/tree-sitter-markdown.git
MD_GRAMMAR_VERSION := v0.5.1
MD_GRAMMAR_DIR := grammars/tree-sitter-markdown
MD_BLOCK_DIR := $(MD_GRAMMAR_DIR)/tree-sitter-markdown/src
MD_INLINE_DIR := $(MD_GRAMMAR_DIR)/tree-sitter-markdown-inline/src
MD_SOURCES := $(MD_BLOCK_DIR)/parser.c $(MD_BLOCK_DIR)/scanner.c $(MD_INLINE_DIR)/parser.c $(MD_INLINE_DIR)/scanner.c
MD_OBJECTS := $(addprefix $(BUILD_DIR)/,markdown-parser.o markdown-scanner.o markdown-inline-parser.o markdown-inline-scanner.o)

# 核心库通过 pkg-config 获取；使用延迟展开，执行 clean 时不查询依赖。
TS_CFLAGS = $(shell $(PKG_CONFIG) --cflags tree-sitter)
TS_LIBS = $(shell $(PKG_CONFIG) --libs tree-sitter)

# 编辑器主体和第三方解析器分别编译，避免每次修改主体都重编 grammar。
CFLAGS ?= -std=c17 -O2 -Wall -Wextra
PARSER_CFLAGS ?= -std=c11 -O2
EDITOR_OBJ := $(BUILD_DIR)/$(notdir $(SOURCE:.c=.o))
PARSER_OBJ := $(BUILD_DIR)/tree-sitter-c-parser.o
NASM_PARSER_OBJ := $(BUILD_DIR)/tree-sitter-nasm-parser.o
GRAMMAR_OBJECTS := $(PARSER_OBJ) $(NASM_PARSER_OBJ) $(MD_OBJECTS)
OBJECTS := $(EDITOR_OBJ) $(GRAMMAR_OBJECTS)
CONFIG_STAMP := $(BUILD_DIR)/config.stamp

# macOS 原生电池接口需要链接系统框架；Linux 使用 procfs 与 sysfs，无需额外链接库。
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
PLATFORM_LIBS := -framework IOKit -framework CoreFoundation
else
PLATFORM_LIBS :=
endif

# 默认目标：构建编辑器。
.DEFAULT_GOAL := all
.PHONY: all check-deps clean distclean FORCE test-syntax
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

$(NASM_PARSER_SRC): | check-deps
	@command -v $(GIT) >/dev/null 2>&1 || { echo '缺少 Git，请先安装 Git。' >&2; exit 1; }
	@mkdir -p "$(dir $(NASM_GRAMMAR_DIR))"
	@set -e; \
	if [ -e "$(NASM_GRAMMAR_DIR)" ]; then \
	    echo 'Grammar 目录已存在但缺少 parser.c，请检查该目录。' >&2; exit 1; \
	fi; \
	tmp=$$(mktemp -d "$(NASM_GRAMMAR_DIR).tmp.XXXXXX"); \
	trap 'rm -rf "$$tmp"' EXIT; \
	trap 'exit 1' HUP INT TERM; \
	echo '正在下载 Tree-sitter NASM Grammar $(NASM_GRAMMAR_VERSION)...'; \
	$(GIT) clone --depth 1 --branch "$(NASM_GRAMMAR_VERSION)" --single-branch "$(NASM_GRAMMAR_URL)" "$$tmp"; \
	test -f "$$tmp/src/parser.c"; \
	mv "$$tmp" "$(NASM_GRAMMAR_DIR)"

# 两套 Markdown 解析器来自同一仓库，通过单一下载目标避免并行下载冲突。
$(MD_BLOCK_DIR)/parser.c: | check-deps
	@mkdir -p "$(dir $(MD_GRAMMAR_DIR))"
	@set -e; \
	if [ -e "$(MD_GRAMMAR_DIR)" ]; then \
	    echo 'Markdown grammar 目录不完整，请检查该目录。' >&2; exit 1; \
	fi; \
	tmp=$$(mktemp -d "$(MD_GRAMMAR_DIR).tmp.XXXXXX"); \
	trap 'rm -rf "$$tmp"' EXIT; \
	trap 'exit 1' HUP INT TERM; \
	$(GIT) clone --depth 1 --branch "$(MD_GRAMMAR_VERSION)" --single-branch "$(MD_GRAMMAR_URL)" "$$tmp"; \
	for dir in tree-sitter-markdown tree-sitter-markdown-inline; do \
	    test -f "$$tmp/$$dir/src/parser.c" && test -f "$$tmp/$$dir/src/scanner.c" || exit 1; \
	done; \
	mv "$$tmp" "$(MD_GRAMMAR_DIR)"

$(filter-out $(MD_BLOCK_DIR)/parser.c,$(MD_SOURCES)): | $(MD_BLOCK_DIR)/parser.c
	@test -f "$@" || { echo 'Markdown grammar 缺少 $@，请检查目录。' >&2; exit 1; }

$(BUILD_DIR)/markdown-parser.o: $(MD_BLOCK_DIR)/parser.c $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(MD_BLOCK_DIR)" -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/markdown-scanner.o: $(MD_BLOCK_DIR)/scanner.c $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(MD_BLOCK_DIR)" -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/markdown-inline-parser.o: $(MD_INLINE_DIR)/parser.c $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(MD_INLINE_DIR)" -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/markdown-inline-scanner.o: $(MD_INLINE_DIR)/scanner.c $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(MD_INLINE_DIR)" -MMD -MP -c "$<" -o "$@"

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

$(NASM_PARSER_OBJ): $(NASM_PARSER_SRC) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(PARSER_CFLAGS) -I"$(NASM_GRAMMAR_DIR)/src" -MMD -MP -c "$<" -o "$@"

# 链接编辑器、C grammar、Tree-sitter 核心库及平台相关系统框架。
$(TARGET): $(OBJECTS) $(CONFIG_STAMP)
	$(CC) $(LDFLAGS) $(OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

# 使用真实 Tree-sitter 验证增量语法树、局部高亮和智能编辑。
$(BUILD_DIR)/syntax-smart-test: tests/syntax_smart.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/syntax_smart.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

$(BUILD_DIR)/syntax-nasm-test: tests/syntax_nasm.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/syntax_nasm.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

$(BUILD_DIR)/syntax-markdown-test: tests/syntax_markdown.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/syntax_markdown.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

$(BUILD_DIR)/markdown-render-test: tests/markdown_render.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/markdown_render.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

$(BUILD_DIR)/markdown-optimization-test: tests/markdown_optimization.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/markdown_optimization.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

test-syntax: $(BUILD_DIR)/syntax-smart-test $(BUILD_DIR)/syntax-nasm-test $(BUILD_DIR)/syntax-markdown-test $(BUILD_DIR)/markdown-render-test $(BUILD_DIR)/markdown-optimization-test
	./$(BUILD_DIR)/syntax-smart-test
	./$(BUILD_DIR)/syntax-nasm-test
	./$(BUILD_DIR)/syntax-markdown-test
	./$(BUILD_DIR)/markdown-render-test
	./$(BUILD_DIR)/markdown-optimization-test

# 删除编译产物，但保留已经下载的 grammar，便于离线重新编译。
clean:
	$(RM) -r "$(BUILD_DIR)" "$(TARGET)"

# 彻底清理：额外删除本地下载的 grammar，下次 make 时重新下载。
distclean: clean
	$(RM) -r "$(GRAMMAR_DIR)" "$(NASM_GRAMMAR_DIR)" "$(MD_GRAMMAR_DIR)"

# 自动载入编译器生成的依赖文件；首次构建时这些文件不存在也不会报错。
-include $(OBJECTS:.o=.d)

.PHONY: test-performance benchmark
$(BUILD_DIR)/performance-v2-test: tests/performance_v2.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/performance_v2.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

$(BUILD_DIR)/benchmark-v2: tests/benchmark_v2.c skyvim.c $(GRAMMAR_OBJECTS) $(CONFIG_STAMP) | $(BUILD_DIR) check-deps
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TS_CFLAGS) $(LDFLAGS) tests/benchmark_v2.c $(GRAMMAR_OBJECTS) $(TS_LIBS) $(PLATFORM_LIBS) $(LDLIBS) -o "$@"

test-performance: $(TARGET) $(BUILD_DIR)/performance-v2-test
	./$(BUILD_DIR)/performance-v2-test
	python3 tests/performance_events.py
	python3 tests/performance.py --check ./skyvim

benchmark: $(BUILD_DIR)/benchmark-v2
	./$(BUILD_DIR)/benchmark-v2
