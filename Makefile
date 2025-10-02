.PHONY: all linux windows linux_debug windows_debug clean run_windows


GAME_NAME := untitled_witchy_game


#--------------------------------------

CXX = g++
CXXFLAGS = -Wall -std=c++17 -Wextra -Isrc -Isrc/include
# Size-focused opts (safe for release; harmless for Linux)
CXXFLAGS += -O2 -ffunction-sections -fdata-sections -flto
LDFLAGS_WIN_RELEASE := -Wl,--gc-sections -s -static-libstdc++ -static-libgcc -flto
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

######################################
# Linux raylib (installed from pacman)
RAYLIB_LIN_INC := /usr/include
RAYLIB_LIN_LIB := /usr/lib
######################################

########################
# Windows raylib (mingw)
RAYLIB_WIN_INC := $(HOME)/raylib/src
RAYLIB_WIN_LIB := $(HOME)/raylib/build-win/raylib
WINDOWS_CC = x86_64-w64-mingw32-g++
WIN_SYS_LIBS = -lopengl32 -lgdi32 -lwinmm -lshell32 -luser32 -lkernel32
########################

SRC := $(shell find src -name '*.cpp')

BUILD_DIR := build
OUT_DIR_RELEASE := $(BUILD_DIR)/release
OUT_DIR_DEBUG := $(BUILD_DIR)/debug

LNX_OUT_RELEASE := $(OUT_DIR_RELEASE)/$(GAME_NAME)
WIN_OUT_RELEASE := $(OUT_DIR_RELEASE)/$(GAME_NAME).exe

LNX_OUT_DEBUG := $(OUT_DIR_DEBUG)/$(GAME_NAME)
WIN_OUT_DEBUG := $(OUT_DIR_DEBUG)/$(GAME_NAME).exe

all: clean linux windows linux_debug windows_debug

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OUT_DIR_RELEASE): | $(BUILD_DIR)
	mkdir -p $(OUT_DIR_RELEASE)

$(OUT_DIR_DEBUG): | $(BUILD_DIR)
	mkdir -p $(OUT_DIR_DEBUG)

linux: $(SRC) | $(OUT_DIR_RELEASE)
	$(CXX) $(CXXFLAGS) -I$(RAYLIB_LIN_INC) $(SRC) -o $(LNX_OUT_RELEASE) \
		-L$(RAYLIB_LIN_LIB) $(LIBS)
	@echo "Built $(LNX_OUT_RELEASE)"

 windows: $(SRC) | $(OUT_DIR_RELEASE)
	$(WINDOWS_CC) $(CXXFLAGS) -I$(RAYLIB_WIN_INC) $(SRC) \
		"$(RAYLIB_WIN_LIB)/libraylib.a" \
		-o $(WIN_OUT_RELEASE) $(WIN_SYS_LIBS) $(LDFLAGS_WIN_RELEASE)
	@echo "Built $(WIN_OUT_RELEASE)"

 windows_debug: $(SRC) | $(OUT_DIR_DEBUG)
	$(WINDOWS_CC) $(CXXFLAGS) -g -O0 -I$(RAYLIB_WIN_INC) $(SRC) \
		"$(RAYLIB_WIN_LIB)/libraylib.a" \
		-o $(WIN_OUT_DEBUG) $(WIN_SYS_LIBS)
	@echo "Built debug $(WIN_OUT_DEBUG)"

linux_debug: $(SRC) | $(OUT_DIR_DEBUG)
	$(CXX) $(CXXFLAGS) -g -O0 -I$(RAYLIB_LIN_INC) $(SRC) -o $(LNX_OUT_DEBUG) \
		-L$(RAYLIB_LIN_LIB) $(LIBS)
	@echo "Built debug $(LNX_OUT_DEBUG)"

run_linux: linux
	@echo "Running $(LNX_OUT_RELEASE)..."
	@./$(LNX_OUT_RELEASE)

WIN_STAGE_DIR ?= /mnt/c/tftp/untitled_witchy_game
WIN_STAGE_EXE := $(WIN_STAGE_DIR)/$(GAME_NAME).exe
WIN_ASSET_DIR  ?= $(abspath .)
WIN_ASSET_WINC := $(shell wslpath -w '$(WIN_ASSET_DIR)')
WIN_ASSET_UNC  := $(subst \\wsl.localhost,\\wsl$$,$(WIN_ASSET_WINC))
run_windows: windows
	@echo "Staging EXE to Windows..."
	@mkdir -p '$(WIN_STAGE_DIR)'
	@cp '$(WIN_OUT_RELEASE)' '$(WIN_STAGE_EXE)'
	@echo "Launching on Windows via PSDrive (no asset copy)..."
	@powershell.exe -NoProfile -Command '$$root="$(WIN_ASSET_UNC)"; $$exe="$(shell wslpath -w '$(WIN_STAGE_EXE)')"; if (Get-PSDrive W -ErrorAction SilentlyContinue) { Remove-PSDrive W -Force; }; New-PSDrive -Name W -PSProvider FileSystem -Root $$root | Out-Null; Start-Process -FilePath $$exe -WorkingDirectory "W:\"; Start-Sleep -Milliseconds 200; Remove-PSDrive W -Force'

clean:
	rm -rf $(OUT_DIR_RELEASE)/* $(OUT_DIR_DEBUG)/*

