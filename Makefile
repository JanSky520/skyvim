# SkyVim — GNU make, macOS and Linux. Ordinary builds do not access the network.
.DEFAULT_GOAL := all
CC ?= cc
PKG_CONFIG ?= pkg-config
GIT ?= git
INSTALL ?= install
DESTDIR ?=
BUILD_DIR ?= build
PROGRAM := svim

# Prefer a complete checkout in .deps, or reuse the older grammars directory.
# Leave an explicit DEPS_DIR untouched, and use .deps for fresh downloads.
GRAMMAR_FILES := tree-sitter-c/src/parser.c \
                 tree-sitter-nasm/src/parser.c \
                 tree-sitter-html/src/parser.c \
                 tree-sitter-html/src/scanner.c \
                 tree-sitter-css/src/parser.c \
                 tree-sitter-css/src/scanner.c \
                 tree-sitter-make/src/parser.c \
                 tree-sitter-markdown/tree-sitter-markdown/src/parser.c \
                 tree-sitter-markdown/tree-sitter-markdown/src/scanner.c \
                 tree-sitter-markdown/tree-sitter-markdown-inline/src/parser.c \
                 tree-sitter-markdown/tree-sitter-markdown-inline/src/scanner.c
grammar_files_in = $(addprefix $(1)/,$(GRAMMAR_FILES))
complete_grammar_dir = $(if $(filter-out $(wildcard $(call grammar_files_in,$(1))),$(call grammar_files_in,$(1))),,$(1))
ifeq ($(origin DEPS_DIR),undefined)
  DEPS_DIR := $(or $(call complete_grammar_dir,.deps),$(call complete_grammar_dir,grammars),$(wildcard .deps),$(wildcard grammars),.deps)
endif

CFLAGS ?= -O2
GRAMMAR_CFLAGS ?= -O2
TS_CFLAGS ?= $(shell $(PKG_CONFIG) --cflags tree-sitter 2>/dev/null)
TS_LIBS ?= $(shell $(PKG_CONFIG) --libs tree-sitter 2>/dev/null || printf '%s' '-ltree-sitter')
JPEG_CFLAGS ?= $(shell $(PKG_CONFIG) --cflags libjpeg 2>/dev/null)
JPEG_LIBS ?= $(shell $(PKG_CONFIG) --libs libjpeg 2>/dev/null)
TS_CFLAGS := $(TS_CFLAGS)
TS_LIBS := $(TS_LIBS)
JPEG_LIBS := $(JPEG_LIBS)
ifneq ($(strip $(JPEG_LIBS)),)
  IMAGE_CPPFLAGS := -DSKYVIM_IMAGE_JPEG $(JPEG_CFLAGS)
endif

# Optional: use prebuilt libraries for all grammars instead of compiling sources.
GRAMMAR_LIBS ?=
C_SRC ?= $(DEPS_DIR)/tree-sitter-c/src
NASM_SRC ?= $(DEPS_DIR)/tree-sitter-nasm/src
HTML_SRC ?= $(DEPS_DIR)/tree-sitter-html/src
CSS_SRC ?= $(DEPS_DIR)/tree-sitter-css/src
MAKE_SRC ?= $(DEPS_DIR)/tree-sitter-make/src
MD_SRC ?= $(DEPS_DIR)/tree-sitter-markdown/tree-sitter-markdown/src
MD_INLINE_SRC ?= $(DEPS_DIR)/tree-sitter-markdown/tree-sitter-markdown-inline/src
C_REF ?=
NASM_REF ?=
HTML_REF ?= v0.23.2
CSS_REF ?= v0.23.2
MAKE_REF ?= v1.1.1
MD_REF ?= split_parser

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  PLATFORM_LIBS := -framework CoreFoundation -framework IOKit
  LEAK_CHECK ?= 0
else
  PLATFORM_LIBS :=
  LEAK_CHECK ?= 1
endif

# Use a user bin directory already on PATH when installing locally. Keep
# staging installs and explicit prefixes predictable.
DEFAULT_PREFIX := /usr/local
ifneq ($(filter install uninstall,$(MAKECMDGOALS)),)
ifeq ($(strip $(DESTDIR)),)
ifeq ($(origin PREFIX),undefined)
  PATH_DIRS := $(subst :, ,$(PATH))
  ifneq ($(filter $(HOME)/.local/bin,$(PATH_DIRS)),)
    DEFAULT_PREFIX := $(HOME)/.local
  else ifeq ($(UNAME_S),Darwin)
    BREW_PREFIX := $(shell brew --prefix 2>/dev/null)
    ifneq ($(and $(BREW_PREFIX),$(filter $(BREW_PREFIX)/bin,$(PATH_DIRS))),)
      DEFAULT_PREFIX := $(BREW_PREFIX)
    endif
  endif
endif
endif
endif
PREFIX ?= $(DEFAULT_PREFIX)
BINDIR ?= $(PREFIX)/bin

GRAMMAR_OBJECTS := $(addprefix $(BUILD_DIR)/,c-parser.o nasm-parser.o html-parser.o html-scanner.o css-parser.o css-scanner.o make-parser.o md-parser.o md-scanner.o md-inline-parser.o md-inline-scanner.o)
GRAMMAR_BUILD_FILES := $(GRAMMAR_OBJECTS) $(GRAMMAR_OBJECTS:.o=.d)
ifeq ($(strip $(GRAMMAR_LIBS)),)
  GRAMMAR_OBJS := $(GRAMMAR_OBJECTS)
  GRAMMAR_CONFIG_VALUE := sources $(C_SRC) $(NASM_SRC) $(HTML_SRC) $(CSS_SRC) $(MAKE_SRC) $(MD_SRC) $(MD_INLINE_SRC) $(CC) $(CPPFLAGS) $(TS_CFLAGS) $(GRAMMAR_CFLAGS)
else
  GRAMMAR_OBJS :=
  GRAMMAR_CONFIG_VALUE := libraries
endif
EDITOR_CONFIG := $(BUILD_DIR)/editor-config
GRAMMAR_CONFIG := $(BUILD_DIR)/grammar-config
LINK_CONFIG := $(BUILD_DIR)/link-config
EDITOR_CONFIG_VALUE := $(CC) $(CPPFLAGS) $(TS_CFLAGS) $(IMAGE_CPPFLAGS) $(CFLAGS)
LINK_LIBS := $(GRAMMAR_LIBS) $(TS_LIBS) $(JPEG_LIBS) $(PLATFORM_LIBS) $(LDLIBS)
LINK_CONFIG_VALUE := $(CC) $(LDFLAGS) $(LINK_LIBS)
REGRESSION_SOURCE := tests/regression.c
shell_quote = '$(subst ','"'"',$(1))'
write_config = printf '%s\n' $(call shell_quote,$(1)) > "$@.tmp" && mv -f "$@.tmp" "$@"

.PHONY: all deps check-deps check-tests clean install uninstall test test-fast help
all: $(PROGRAM)

# Track changes to build options without rebuilding on an unchanged invocation.
# Ignore old .d files when include paths or grammar sources may have moved.
ifeq ($(shell cat "$(EDITOR_CONFIG)" 2>/dev/null),$(EDITOR_CONFIG_VALUE))
  -include $(BUILD_DIR)/skyvim.d
else
  .PHONY: $(EDITOR_CONFIG)
endif
ifeq ($(shell cat "$(GRAMMAR_CONFIG)" 2>/dev/null),$(GRAMMAR_CONFIG_VALUE))
  -include $(GRAMMAR_OBJS:.o=.d)
else
  .PHONY: $(GRAMMAR_CONFIG)
endif
ifneq ($(shell cat "$(LINK_CONFIG)" 2>/dev/null),$(LINK_CONFIG_VALUE))
  .PHONY: $(LINK_CONFIG)
endif

$(PROGRAM): $(BUILD_DIR)/skyvim.o $(GRAMMAR_OBJS) $(GRAMMAR_CONFIG) $(LINK_CONFIG)
	$(CC) $(LDFLAGS) -o "$@" $(filter %.o,$^) $(LINK_LIBS)

$(EDITOR_CONFIG): | $(BUILD_DIR)
	@$(call write_config,$(EDITOR_CONFIG_VALUE))

$(GRAMMAR_CONFIG): | $(BUILD_DIR)
	@$(RM) $(GRAMMAR_BUILD_FILES)
	@$(call write_config,$(GRAMMAR_CONFIG_VALUE))

$(LINK_CONFIG): | $(BUILD_DIR)
	@$(call write_config,$(LINK_CONFIG_VALUE))

$(BUILD_DIR):
	mkdir -p "$@"

check_tree_sitter_headers = printf '%s\n' '\#include <tree_sitter/api.h>' | \
  $(CC) $(CPPFLAGS) $(TS_CFLAGS) $(CFLAGS) -std=c11 -x c -fsyntax-only - || \
  { echo 'Install the Tree-sitter runtime development headers or set TS_CFLAGS.' >&2; exit 1; }

check-deps:
	@$(check_tree_sitter_headers)

$(BUILD_DIR)/skyvim.o: skyvim.c $(EDITOR_CONFIG) | $(BUILD_DIR)
	@$(check_tree_sitter_headers)
	$(CC) $(CPPFLAGS) $(TS_CFLAGS) $(IMAGE_CPPFLAGS) $(CFLAGS) -std=c11 -MMD -MP -c "$<" -o "$@"

# Each grammar has its own generated tree_sitter/parser.h. Do not mix include paths.
define compile_grammar
$(BUILD_DIR)/$(1).o: $(2)/$(3).c $(GRAMMAR_CONFIG) | $(BUILD_DIR)
	$$(CC) $$(CPPFLAGS) $$(TS_CFLAGS) $$(GRAMMAR_CFLAGS) -std=c11 -I"$(2)" -MMD -MP -c "$$<" -o "$$@"
endef
$(eval $(call compile_grammar,c-parser,$(C_SRC),parser))
$(eval $(call compile_grammar,nasm-parser,$(NASM_SRC),parser))
$(eval $(call compile_grammar,html-parser,$(HTML_SRC),parser))
$(eval $(call compile_grammar,html-scanner,$(HTML_SRC),scanner))
$(eval $(call compile_grammar,css-parser,$(CSS_SRC),parser))
$(eval $(call compile_grammar,css-scanner,$(CSS_SRC),scanner))
$(eval $(call compile_grammar,make-parser,$(MAKE_SRC),parser))
$(eval $(call compile_grammar,md-parser,$(MD_SRC),parser))
$(eval $(call compile_grammar,md-scanner,$(MD_SRC),scanner))
$(eval $(call compile_grammar,md-inline-parser,$(MD_INLINE_SRC),parser))
$(eval $(call compile_grammar,md-inline-scanner,$(MD_INLINE_SRC),scanner))

# Give a useful message for absent generated parser sources.
$(C_SRC)/parser.c $(NASM_SRC)/parser.c $(HTML_SRC)/parser.c $(HTML_SRC)/scanner.c $(CSS_SRC)/parser.c $(CSS_SRC)/scanner.c $(MAKE_SRC)/parser.c $(MD_SRC)/parser.c $(MD_SRC)/scanner.c $(MD_INLINE_SRC)/parser.c $(MD_INLINE_SRC)/scanner.c:
	@echo "Missing $@; run 'make deps' or set the grammar source paths/GRAMMAR_LIBS." >&2; exit 1

# Explicit network operation. Existing checkouts are never updated or overwritten.
deps:
	mkdir -p "$(DEPS_DIR)"
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-c" ]; then $(GIT) clone $(if $(strip $(C_REF)),--branch "$(C_REF)") --depth 1 https://github.com/tree-sitter/tree-sitter-c.git "$(DEPS_DIR)/tree-sitter-c"; fi
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-nasm" ]; then $(GIT) clone $(if $(strip $(NASM_REF)),--branch "$(NASM_REF)") --depth 1 https://github.com/naclsn/tree-sitter-nasm.git "$(DEPS_DIR)/tree-sitter-nasm"; fi
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-html" ]; then $(GIT) clone $(if $(strip $(HTML_REF)),--branch "$(HTML_REF)") --depth 1 https://github.com/tree-sitter/tree-sitter-html.git "$(DEPS_DIR)/tree-sitter-html"; fi
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-css" ]; then $(GIT) clone $(if $(strip $(CSS_REF)),--branch "$(CSS_REF)") --depth 1 https://github.com/tree-sitter/tree-sitter-css.git "$(DEPS_DIR)/tree-sitter-css"; fi
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-make" ]; then $(GIT) clone $(if $(strip $(MAKE_REF)),--branch "$(MAKE_REF)") --depth 1 https://github.com/tree-sitter-grammars/tree-sitter-make.git "$(DEPS_DIR)/tree-sitter-make"; fi
	@if [ ! -d "$(DEPS_DIR)/tree-sitter-markdown" ]; then $(GIT) clone $(if $(strip $(MD_REF)),--branch "$(MD_REF)") --depth 1 https://github.com/tree-sitter-grammars/tree-sitter-markdown.git "$(DEPS_DIR)/tree-sitter-markdown"; fi
	@for f in $(foreach f,$(call grammar_files_in,$(DEPS_DIR)),"$(f)"); do test -f "$$f" || { echo "Missing generated source: $$f" >&2; exit 1; }; done

install: $(PROGRAM)
	$(INSTALL) -d $(call shell_quote,$(DESTDIR)$(BINDIR))
	$(INSTALL) -m 755 "$(PROGRAM)" $(call shell_quote,$(DESTDIR)$(BINDIR)/$(PROGRAM))
	@if [ -z $(call shell_quote,$(DESTDIR)) ]; then \
	  bin=$(call shell_quote,$(BINDIR)); \
	  case ":$$PATH:" in \
	    *":$$bin:"*|*":$$bin/:"*) ;; \
	    *) printf 'Add %s to PATH to run $(PROGRAM) from any directory.\n' "$$bin" ;; \
	  esac; \
	fi

uninstall:
	$(RM) $(call shell_quote,$(DESTDIR)$(BINDIR)/$(PROGRAM))

check-tests:
	@test -f "$(REGRESSION_SOURCE)" || { echo 'Regression suite unavailable: $(REGRESSION_SOURCE) is missing.' >&2; exit 1; }

test: $(GRAMMAR_OBJS) | check-tests $(BUILD_DIR)
	@set -eu; for flags in '' '-DNERD_MARKDOWN_ICON_WIDTH=2' '-DNERD_MARKDOWN_ICONS=0 -DSKYVIM_TS_PARSE_OPTIONS=0'; do \
	  $(CC) $(CPPFLAGS) $(TS_CFLAGS) $(IMAGE_CPPFLAGS) -std=c11 -O0 -g -fsanitize=address,undefined -fno-sanitize-recover=all $$flags "$(REGRESSION_SOURCE)" $(GRAMMAR_OBJS) $(LDFLAGS) $(LINK_LIBS) -o "$(BUILD_DIR)/regression"; \
	  ASAN_OPTIONS=detect_leaks=$(LEAK_CHECK):halt_on_error=1 "$(BUILD_DIR)/regression"; \
	done

test-fast: $(GRAMMAR_OBJS) | check-tests $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(TS_CFLAGS) $(IMAGE_CPPFLAGS) -std=c11 -O2 "$(REGRESSION_SOURCE)" $(GRAMMAR_OBJS) $(LDFLAGS) $(LINK_LIBS) -o "$(BUILD_DIR)/regression-fast"
	"$(BUILD_DIR)/regression-fast"

clean:
	$(RM) "$(PROGRAM)" skyvim "$(BUILD_DIR)/skyvim.o" "$(BUILD_DIR)/skyvim.d" "$(EDITOR_CONFIG)" "$(EDITOR_CONFIG).tmp" "$(GRAMMAR_CONFIG)" "$(GRAMMAR_CONFIG).tmp" "$(LINK_CONFIG)" "$(LINK_CONFIG).tmp" $(GRAMMAR_BUILD_FILES) "$(BUILD_DIR)/regression" "$(BUILD_DIR)/regression-fast"

help:
	@printf '%s\n' \
	  'make deps        Fetch missing grammar sources (network; no updates)' \
	  'make [-j]        Build $(PROGRAM) offline using .deps or grammars' \
	  'make check-deps  Check the Tree-sitter runtime headers' \
	  'make test        Run three ASan/UBSan variants (requires $(REGRESSION_SOURCE))' \
	  'make test-fast   Run optimized regression tests (requires $(REGRESSION_SOURCE))' \
	  'make install     Install $(PROGRAM) into BINDIR' \
	  'make uninstall   Remove $(PROGRAM) from BINDIR' \
	  'make clean       Remove build products; keep dependency sources' \
	  'Build options: BUILD_DIR DEPS_DIR CC CPPFLAGS CFLAGS GRAMMAR_CFLAGS LDFLAGS LDLIBS' \
	  'Dependencies: TS_CFLAGS TS_LIBS GRAMMAR_LIBS JPEG_CFLAGS JPEG_LIBS (empty JPEG_LIBS disables JPEG)' \
	  'Install options: PREFIX BINDIR DESTDIR'
