# =============================================================
#  Портируемый Makefile (Linux + Windows)
#
#  Требует GNU Make (make / gmake / mingw32-make). NMake не подходит.
#
#  Флаги предупреждений приведены в соответствие с CMakeLists.txt
#  (профиль common_warnings + опциональные проверки).
#
#  Опции (можно задавать из командной строки):
#    make BUILD=debug
#    make ENABLE_STRICT_ERRORS=1
#    make ENABLE_GCC_ANALYZER=0
#    make DISABLE_VLA=1
#    make ENABLE_C_COMPAT_WARNINGS=1
#    make ENABLE_AGGRESSIVE_GCC_WARNINGS=1
#    make WARNING_FLAGS="..."      # полностью переопределить
# =============================================================

# ---------- определение платформы ----------
#
# Если переменная окружения OS равна "Windows_NT" — считаем, что
# мы на Windows. Иначе — POSIX-система (Linux, macOS, *BSD).
#
# UNAME_S = вывод `uname -s` (например, "MINGW64_NT-10.0-19045",
# "MSYS_NT-...", "CYGWIN_NT-...", "Linux", "Darwin").
# Он используется только для определения, работаем ли мы внутри
# POSIX-совместимого слоя (MSYS2/Cygwin/Git Bash), где доступны
# POSIX-утилиты и /dev/null.
ifeq ($(OS),Windows_NT)
    HOST_OS := windows
    EXEEXT  := .exe
    UNAME_S := $(shell uname -s 2>NUL)
    ifneq (,$(findstring MINGW,$(UNAME_S))$(findstring MSYS,$(UNAME_S))$(findstring CYGWIN,$(UNAME_S)))
        POSIX_ENV := 1
    endif
else
    HOST_OS   := unix
    EXEEXT    :=
    POSIX_ENV := 1
endif

# ---------- портируемые команды файловой системы ----------
#
# В POSIX-окружении используем mkdir -p / rm -rf.
# В чистом cmd.exe — их Windows-аналоги.
# $(1) — первый аргумент функции (путь), передаётся через $(call ...).
ifeq ($(POSIX_ENV),1)
    MKDIR_P = mkdir -p "$(1)"
    RM_RF   = rm -rf "$(1)"
else
    MKDIR_P = if not exist "$(1)" mkdir "$(1)"
    RM_RF   = if exist "$(1)" rmdir /s /q "$(1)"
endif

# ---------- способ подавления stderr в $(shell ...) ----------
#
# $(shell ...) вызывает shell, которым пользуется make:
#   - на Windows с mingw32-make.exe по умолчанию это cmd.exe;
#   - при запуске из MSYS2/Git Bash (SHELL=sh) — sh.
#
# В cmd.exe нет /dev/null, в sh нет NUL. Поэтому выбираем
# нужное имя устройства в зависимости от платформы.
#
# ВАЖНО: если на Windows вы запускаете mingw32-make.exe из
# MSYS2/Git Bash, но HOST_OS определился как windows —
# переопределите: make ERR_DEVNULL=/dev/null ...
ifeq ($(HOST_OS),windows)
    ERR_DEVNULL := NUL
else
    ERR_DEVNULL := /dev/null
endif

# ---------- режим сборки (debug | release) ----------
#
# BUILD проверяется на допустимое значение сразу, чтобы ошибка
# опечатки не проявилась на этапе компиляции.
BUILD ?= release
ifeq ($(filter $(BUILD),debug release),)
    $(error BUILD must be 'debug' or 'release', got '$(BUILD)')
endif

# ---------- тулчейн ----------
#
# CC/LDFLAGS/LDLIBS можно переопределить из командной строки или
# окружения (используется `?=`).
# CFLAGS намеренно НЕ задаётся через `?=` в окончательном виде:
# ниже он формируется из базовых флагов + профиля предупреждений.
CC      ?= gcc
LDFLAGS ?=
LDLIBS  ?=

# ---------- определение компилятора ----------
#
# Запускаем $(CC) --version один раз. stderr подавляем через
# ERR_DEVNULL, чтобы при отсутствии компилятора не было шума в
# консоли от shell. $(shell ...) захватывает только stdout,
# поэтому в CC_VERSION попадёт либо строка версии, либо пусто.
#
# Встроенные функции Make (findstring, ifneq) не зависят от shell
# и работают одинаково в cmd.exe и sh — в отличие от grep/&&/||.
CC_VERSION := $(shell $(CC) --version 2>$(ERR_DEVNULL))

ifneq (,$(findstring clang,$(CC_VERSION)))
    CC_IS_CLANG := 1
else
    CC_IS_CLANG := 0
endif

ifneq (,$(findstring GCC,$(CC_VERSION)))
    CC_IS_GCC := 1
else
    CC_IS_GCC := 0
endif

# ---------- опции проверок ----------
#
# 1 = включено, 0 = выключено.
ENABLE_GCC_ANALYZER             ?= 1
DISABLE_VLA                     ?= 0
ENABLE_STRICT_ERRORS            ?= 1
ENABLE_C_COMPAT_WARNINGS        ?= 0
ENABLE_AGGRESSIVE_GCC_WARNINGS  ?= 1

# ---------- профиль предупреждений ----------
#
# ВАЖНО: часть флагов требует современного GCC:
#   -Wdangling-pointer=2, -Wuse-after-free=3   — GCC 12+
#   -fanalyzer                                 — GCC 10+
#   -Wstringop-overflow=4                      — GCC 11+
#   -Wcast-align=strict                        — GCC 9+
# На старом GCC компилятор сообщит "unrecognized command line option".
# В этом случае либо обновите компилятор, либо уберите флаг из
# соответствующего набора ниже (или задайте WARNING_FLAGS вручную).

# --- общие предупреждения (GCC + Clang) ---
#
WARNINGS_BASE := \
    -Wall \
    -Wextra \
    -pedantic \
    -Wstrict-prototypes \
    -Wmissing-prototypes \
    -Wcast-function-type \
    -Wbad-function-cast \
    -Wshadow \
    -Wconversion \
    -Wsign-conversion \
    -Wdouble-promotion \
    -Wfloat-equal \
    -Wenum-conversion \
    -Wformat=2 \
    -Wpointer-arith \
    -Wcast-qual \
    -Wcast-align \
    -Warray-bounds \
    -Wsizeof-pointer-div \
    -Wsizeof-pointer-memaccess \
    -Walloca \
    -Wswitch-enum \
    -Wswitch-default \
    -Wimplicit-fallthrough \
    -Wmissing-field-initializers \
    -Wundef \
    -Wpadded \
    -Wpacked

# --- дополнительные флаги только для GCC ---
WARNINGS_GCC := \
    -Woverflow \
    -Wwrite-strings \
    -Wold-style-definition \
    -Wnull-dereference \
    -Wduplicated-cond \
    -Wduplicated-branches \
    -Wlogical-op \
    -Wjump-misses-init \
    -Wstrict-overflow=2 \
    -Wstrict-aliasing=2 \
    -Wnested-externs \
    -Wredundant-decls \
    -Wdangling-pointer=2 \
    -Wuse-after-free=3 \
    -Wcast-align=strict \
    -Wshift-overflow=2 \
    -Wformat-overflow=2 \
    -Wformat-truncation=2 \
    -Wstringop-truncation \
    -Wsizeof-array-argument \
    -Walloc-zero \
    -Wtrampolines \
    -Wunsuffixed-float-constants

# --- строгие ошибки (ENABLE_STRICT_ERRORS=1) ---
#
# Превращает в ошибки нарушения, которые стандарт C11 и так
# запрещает (implicit-function-declaration, implicit-int и т.д.),
# но которые компилятор по умолчанию может пропустить с warning.
WARNINGS_STRICT_ERRORS := \
    -Werror=implicit-function-declaration \
    -Werror=implicit-int \
    -Werror=int-conversion \
    -Werror=incompatible-pointer-types \
    -Werror=return-type \
    -Werror=strict-prototypes

# --- запрет VLA (DISABLE_VLA=1) ---
WARNINGS_VLA := -Wvla -Werror=vla

# --- совместимость со старыми стандартами C ---
# -Wdeclaration-after-statement есть и в GCC, и в Clang.
# -Wc90-c99-compat / -Wc99-c11-compat — только GCC.
WARNINGS_C_COMPAT      := -Wdeclaration-after-statement
WARNINGS_C_COMPAT_GCC  := -Wc90-c99-compat -Wc99-c11-compat

# --- агрессивные проверки GCC (ENABLE_AGGRESSIVE_GCC_WARNINGS=1) ---
#
# Уровни 2/4 строже базовых. -Wstringop-overflow=4 требует GCC 11+.
WARNINGS_AGGRESSIVE_GCC := -Wstringop-overflow=4 -Warray-bounds=2

# ---------- сборка итогового набора WARNING_FLAGS ----------
#
# Порядок применения:
#   1. WARNINGS_BASE (для всех компиляторов)
#   2. WARNINGS_GCC (только если CC_IS_GCC=1)
#   3. Опциональные наборы (по флагам ENABLE_*/DISABLE_*)
#
# Полностью переопределить набор можно так:
#   make WARNING_FLAGS="-Wall -Wextra"
# (в этом случае все опции ENABLE_* фактически игнорируются,
#  но сами флаги ENABLE_* останутся видны в `make info`).
WARNING_FLAGS := $(WARNINGS_BASE)

ifeq ($(CC_IS_GCC),1)
    WARNING_FLAGS += $(WARNINGS_GCC)

    # Статический анализатор GCC.
    # Здесь проверка не делается — на старом GCC флаг не распознается,
    # и компилятор сообщит об ошибке. Отключите: ENABLE_GCC_ANALYZER=0.
    ifeq ($(ENABLE_GCC_ANALYZER),1)
        WARNING_FLAGS += -fanalyzer
    endif

    # Агрессивные проверки строк/массивов.
    ifeq ($(ENABLE_AGGRESSIVE_GCC_WARNINGS),1)
        WARNING_FLAGS += $(WARNINGS_AGGRESSIVE_GCC)
    endif
endif

# Совместимость со старыми стандартами C.
ifeq ($(ENABLE_C_COMPAT_WARNINGS),1)
    WARNING_FLAGS += $(WARNINGS_C_COMPAT)
    ifeq ($(CC_IS_GCC),1)
        WARNING_FLAGS += $(WARNINGS_C_COMPAT_GCC)
    endif
endif

# Строгие ошибки.
ifeq ($(ENABLE_STRICT_ERRORS),1)
    WARNING_FLAGS += $(WARNINGS_STRICT_ERRORS)
endif

# Запрет VLA.
ifeq ($(DISABLE_VLA),1)
    WARNING_FLAGS += $(WARNINGS_VLA)
endif

# ---------- флаги компиляции ----------
#
# CFLAGS формируется из трёх частей:
#   1. -std=c11               — стандарт языка (как CMAKE_C_STANDARD 11)
#   2. -Iinclude -MMD -MP     — пути включений и авто-генерация .d
#   3. $(WARNING_FLAGS)       — профиль предупреждений
#
# Если нужно переопределить стандарт или пути — задайте CFLAGS
# из командной строки: make CFLAGS="-std=c17 -Iinclude -MMD -MP"
# (тогда WARNING_FLAGS добавятся поверх вашего значения).
CFLAGS  ?= -std=c11
CFLAGS  += -Iinclude -MMD -MP
CFLAGS  += $(WARNING_FLAGS)

ifeq ($(BUILD),debug)
    # Debug: без оптимизаций, максимальная отладочная информация,
    # сохранение frame pointer (упрощает backtrace в gdb и санитайзерах).
    CFLAGS  += -O0 -g3 -fno-omit-frame-pointer
    LDFLAGS +=
else
    # Release: оптимизация, без отладочной информации.
    CFLAGS  += -O2 -g0
    ifeq ($(HOST_OS),windows)
        # Убираем зависимость от libgcc_s_seh-1.dll и libwinpthread-1.dll;
        # UCRT остаётся динамическим (api-ms-win-crt-* → ucrtbase.dll),
        # это штатный режим для MSYS2 UCRT64 и работает на Windows 10+.
        LDFLAGS += -static
    endif
endif

# ---------- имя запускаемого файла ----------
BIN_NAME := temp_stats

# ---------- пути ----------
#
# Объектные файлы и бинарник разделены по режиму сборки
# (build/debug, build/release), чтобы переключение BUILD не
# требовало clean.
SRC_DIR := src
OBJ_DIR := build/$(BUILD)
BIN     := $(OBJ_DIR)/$(BIN_NAME)$(EXEEXT)

# Список всех .c в src/ и соответствующих .o в $(OBJ_DIR).
# DEPS — .d-файлы, автоматически генерируемые флагом -MMD.
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# ---------- цели ----------
all: $(BIN)

$(BIN): $(OBJS) | $(OBJ_DIR)
	$(CC) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS)

# Порядок-зависимость `| $(OBJ_DIR)` гарантирует создание каталога
# до компиляции. Это order-only prerequisite: изменение времени
# модификации каталога не приводит к пересборке .o.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@$(call MKDIR_P,$@)

# Подключаем .d-файлы (автоматически сгенерированные зависимости
# от заголовков). Символ '-' подавляет ошибки, если файлов ещё нет.
-include $(DEPS)

# ---------- тесты ----------
#
# Тестовые бинарники линкуются с уже собранными .o из $(OBJ_DIR).
# CFLAGS применяются и при компиляции тестовых .c, и при линковке
# (последнее — чтобы флаги вроде -fanalyzer/sanitize работали и там,
# если они есть в CFLAGS).
TEST_BIN_CSV := $(OBJ_DIR)/test_csv$(EXEEXT)
TEST_BIN_TF  := $(OBJ_DIR)/test_tf$(EXEEXT)

test: $(TEST_BIN_CSV) $(TEST_BIN_TF)
	@echo "--- running tests ($(BUILD)) ---"
	@$(TEST_BIN_CSV)
	@$(TEST_BIN_TF)

$(TEST_BIN_CSV): tests/test_csv_reader.c \
                 $(OBJ_DIR)/csv_reader.o $(OBJ_DIR)/sensor_data.o $(OBJ_DIR)/errors.o | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(TEST_BIN_TF): tests/test_temp_functions.c \
                $(OBJ_DIR)/temp_functions.o $(OBJ_DIR)/sensor_data.o | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# ---------- служебные цели ----------
#
# debug / release — обёртки, переопределяющие BUILD и перезапускающие make.
debug:
	@$(MAKE) BUILD=debug

release:
	@$(MAKE) BUILD=release

# Запуск собранного бинарника с произвольными аргументами:
#   make run ARGS="--help"
run: $(BIN)
	@$(BIN) $(ARGS)

clean:
	@$(call RM_RF,build)

# Диагностика окружения. Показывает, какие значения приняли все
# ключевые переменные — удобно для отладки «почему не применился
# флаг».
info:
	@echo "HOST_OS   = $(HOST_OS)"
	@echo "POSIX_ENV = $(POSIX_ENV)"
	@echo "EXEEXT    = $(EXEEXT)"
	@echo "ERR_DEVNULL = $(ERR_DEVNULL)"
	@echo "BUILD     = $(BUILD)"
	@echo "CC        = $(CC)"
	@echo "CC_IS_GCC = $(CC_IS_GCC)"
	@echo "CC_IS_CLANG = $(CC_IS_CLANG)"
	@echo "CC_VERSION = $(CC_VERSION)"
	@echo "CFLAGS    = $(CFLAGS)"
	@echo "LDFLAGS   = $(LDFLAGS)"
	@echo "BIN       = $(BIN)"
	@echo "ENABLE_GCC_ANALYZER            = $(ENABLE_GCC_ANALYZER)"
	@echo "DISABLE_VLA                    = $(DISABLE_VLA)"
	@echo "ENABLE_STRICT_ERRORS           = $(ENABLE_STRICT_ERRORS)"
	@echo "ENABLE_C_COMPAT_WARNINGS       = $(ENABLE_C_COMPAT_WARNINGS)"
	@echo "ENABLE_AGGRESSIVE_GCC_WARNINGS = $(ENABLE_AGGRESSIVE_GCC_WARNINGS)"

.PHONY: all debug release test run clean info