# Warrior Makefile
# Security-aware orchestration layer

# Project info
PROJECT = warrior
VERSION = 0.1.0

# Directories
SRC_DIR = src
BUILD_DIR = build
DIST_DIR = dist
PLUGIN_DIR = plugins
DOC_DIR = docs
TEST_DIR = tests

# Installation paths
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
LIBDIR = $(PREFIX)/lib/warrior
PLUGINDIR = $(LIBDIR)/plugins
CONFIGDIR = /etc/warrior
DATADIR = $(PREFIX)/share/warrior

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2 -fPIC
CFLAGS += -D_GNU_SOURCE -D_POSIX_C_SOURCE=200809L
CFLAGS += -DWARRIOR_VERSION=\"$(VERSION)\"
CFLAGS += -I$(SRC_DIR)

# Debug build
DEBUG ?= 0
ifeq ($(DEBUG), 1)
    CFLAGS += -g -O0 -DDEBUG
else
    CFLAGS += -O2
endif

# Sanitizers (for development)
SANITIZE ?= 0
ifeq ($(SANITIZE), 1)
    CFLAGS += -fsanitize=address -fsanitize=undefined
    LDFLAGS += -fsanitize=address -fsanitize=undefined
endif

# Libraries
LDFLAGS = -L$(BUILD_DIR)
LIBS = -lpthread -ldl

# Optional dependencies
USE_LIBEVENT ?= 1
ifeq ($(USE_LIBEVENT), 1)
    CFLAGS += -DUSE_LIBEVENT
    LIBS += -levent
endif

# TOML parser
USE_TOML ?= 1
ifeq ($(USE_TOML), 1)
    CFLAGS += -DUSE_TOML
    LIBS += -ltoml
endif

# YAML parser
USE_YAML ?= 1
ifeq ($(USE_YAML), 1)
    CFLAGS += -DUSE_YAML
    LIBS += -lyaml
endif

# Core sources
CORE_SOURCES = \
    $(SRC_DIR)/core/main.c \
    $(SRC_DIR)/core/version.c \
    $(SRC_DIR)/context/session.c \
    $(SRC_DIR)/context/history.c \
    $(SRC_DIR)/context/workspace.c \
    $(SRC_DIR)/context/pipes.c \
    $(SRC_DIR)/security/policy.c \
    $(SRC_DIR)/security/vault.c \
    $(SRC_DIR)/security/isolation.c \
    $(SRC_DIR)/security/audit.c \
    $(SRC_DIR)/plugins/loader.c \
    $(SRC_DIR)/plugins/registry.c \
    $(SRC_DIR)/event/loop.c \
    $(SRC_DIR)/event/handlers.c

CORE_OBJECTS = $(CORE_SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Plugin sources
CLI_PLUGINS = \
    $(PLUGIN_DIR)/cli/vim.so \
    $(PLUGIN_DIR)/cli/git.so \
    $(PLUGIN_DIR)/cli/gcc.so

AI_PLUGINS = \
    $(PLUGIN_DIR)/ai/local.so \
    $(PLUGIN_DIR)/ai/claude.so \
    $(PLUGIN_DIR)/ai/openai.so

HARDWARE_PLUGINS = \
    $(PLUGIN_DIR)/hardware/usb_dongle.so \
    $(PLUGIN_DIR)/hardware/tpm.so \
    $(PLUGIN_DIR)/hardware/modbus.so

ALL_PLUGINS = $(CLI_PLUGINS) $(AI_PLUGINS) $(HARDWARE_PLUGINS)

# Main targets
.PHONY: all clean install uninstall test docs

all: $(BUILD_DIR)/$(PROJECT) plugins

$(BUILD_DIR)/$(PROJECT): $(CORE_OBJECTS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

# Plugin build rules
plugins: $(ALL_PLUGINS)

$(PLUGIN_DIR)/%.so: $(PLUGIN_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -shared -o $@ $< $(LIBS)

# Installation
install: all
	install -d $(DESTDIR)$(BINDIR)
	install -d $(DESTDIR)$(LIBDIR)
	install -d $(DESTDIR)$(PLUGINDIR)/cli
	install -d $(DESTDIR)$(PLUGINDIR)/ai
	install -d $(DESTDIR)$(PLUGINDIR)/hardware
	install -d $(DESTDIR)$(CONFIGDIR)
	install -d $(DESTDIR)$(CONFIGDIR)/policies
	install -d $(DESTDIR)$(DATADIR)

	install -m 755 $(BUILD_DIR)/$(PROJECT) $(DESTDIR)$(BINDIR)/
	install -m 644 configs/warrior.toml.example $(DESTDIR)$(CONFIGDIR)/warrior.toml
	install -m 644 policies/*.yaml $(DESTDIR)$(CONFIGDIR)/policies/

	# Install plugins if built
	-install -m 755 $(PLUGIN_DIR)/cli/*.so $(DESTDIR)$(PLUGINDIR)/cli/ 2>/dev/null || true
	-install -m 755 $(PLUGIN_DIR)/ai/*.so $(DESTDIR)$(PLUGINDIR)/ai/ 2>/dev/null || true
	-install -m 755 $(PLUGIN_DIR)/hardware/*.so $(DESTDIR)$(PLUGINDIR)/hardware/ 2>/dev/null || true

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(PROJECT)
	rm -rf $(DESTDIR)$(LIBDIR)
	rm -rf $(DESTDIR)$(CONFIGDIR)
	rm -rf $(DESTDIR)$(DATADIR)

# Testing
test: all
	@echo "Running tests..."
	@$(MAKE) -C $(TEST_DIR) test

# Documentation
docs:
	@echo "Generating documentation..."
	@if command -v doxygen >/dev/null 2>&1; then \
		doxygen Doxyfile; \
	else \
		echo "Doxygen not found, skipping documentation generation"; \
	fi

# Cleaning
clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ALL_PLUGINS)
	@$(MAKE) -C $(TEST_DIR) clean

distclean: clean
	rm -rf $(DIST_DIR)

# Development helpers
.PHONY: format check

format:
	@echo "Formatting code..."
	@find $(SRC_DIR) -name '*.c' -o -name '*.h' | xargs clang-format -i

check:
	@echo "Running static analysis..."
	@cppcheck --enable=all --suppress=missingInclude $(SRC_DIR)

# Distribution
.PHONY: dist

dist: clean
	@mkdir -p $(DIST_DIR)
	@tar czf $(DIST_DIR)/$(PROJECT)-$(VERSION).tar.gz \
		--exclude='.git*' \
		--exclude='$(BUILD_DIR)' \
		--exclude='$(DIST_DIR)' \
		--transform "s,^,$(PROJECT)-$(VERSION)/," \
		*

# Help
.PHONY: help

help:
	@echo "Warrior Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all         - Build warrior binary and plugins (default)"
	@echo "  plugins     - Build only plugins"
	@echo "  install     - Install warrior (PREFIX=$(PREFIX))"
	@echo "  uninstall   - Uninstall warrior"
	@echo "  test        - Run test suite"
	@echo "  docs        - Generate documentation"
	@echo "  clean       - Remove build artifacts"
	@echo "  distclean   - Remove all generated files"
	@echo "  format      - Format source code"
	@echo "  check       - Run static analysis"
	@echo "  dist        - Create distribution tarball"
	@echo ""
	@echo "Options:"
	@echo "  DEBUG=1     - Build with debug symbols"
	@echo "  SANITIZE=1  - Build with sanitizers"
	@echo "  PREFIX=path - Installation prefix (default: /usr/local)"
