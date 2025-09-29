.PHONY: all linux windows clean run run_win

CXX = g++
CXXFLAGS = -Wall -std=c++17
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Linux raylib (installed from pacman)
RAYLIB_LIN_INC := /usr/include
RAYLIB_LIN_LIB := /usr/lib

# Windows raylib (mingw)
RAYLIB_WIN_INC := $(HOME)/raylib/src
RAYLIB_WIN_LIB := $(HOME)/raylib/build-win/raylib
WINDOWS_CC = x86_64-w64-mingw32-g++
WIN_SYS_LIBS = -lopengl32 -lgdi32 -lwinmm -lshell32 -luser32 -lkernel32

SRC := $(shell find src -name '*.cpp')

BUILD_DIR := build
LNX_OUT := $(BUILD_DIR)/ronny_game
WIN_OUT := $(BUILD_DIR)/ronny_game.exe

all: linux windows

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

linux: $(SRC) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(RAYLIB_LIN_INC) $(SRC) -o $(LNX_OUT) \
		-L$(RAYLIB_LIN_LIB) $(LIBS)
	@echo "Built $(LNX_OUT)"

windows: $(SRC) | $(BUILD_DIR)
	$(WINDOWS_CC) -std=c++17 -O2 -I$(RAYLIB_WIN_INC) $(SRC) \
		-Wl,--whole-archive "$(RAYLIB_WIN_LIB)/libraylib.a" -Wl,--no-whole-archive \
		-o $(WIN_OUT) $(WIN_SYS_LIBS)
	@echo "Built $(WIN_OUT)"

run_linux: linux windows
	@echo "Running $(LNX_OUT)..."
	@./$(LNX_OUT)

run_windows: windows
	cp "$(WIN_OUT)" "$(TFTP)/ronny_game.exe"
	@echo "Launching on Windows..."
	@cmd.exe /C start "" "$(shell wslpath -w $(TFTP))/ronny_game.exe" || \
	powershell.exe -NoProfile -Command "Start-Process '$(shell wslpath -w $(TFTP))/ronny_game.exe'"

clean:
	rm -rf $(BUILD_DIR)

