# Compiler
CXX = g++

# --- Directories ---
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
LIB_DIR := lib

# --- Compiler Flags ---
CXXFLAGS := -Wall -Wextra -g -std=c++17 -Iinclude -I$(LIB_DIR)/raylib/src

# --- Linker Flags ---
LDFLAGS := -L$(LIB_DIR)/raylib/src
LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm

# --- Project Files ---
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
TARGET := $(BIN_DIR)/congested-pacman

RAYLIB_LIB := $(LIB_DIR)/raylib/src/libraylib.a

# --- Build Rules ---

.PHONY: all
all: $(TARGET)

$(RAYLIB_LIB):
	@echo "--- Building Raylib ---"
	@$(MAKE) -s -C $(LIB_DIR)/raylib/src PLATFORM=PLATFORM_DESKTOP

$(TARGET): $(OBJS) $(RAYLIB_LIB)
	@echo "--- Linking $(TARGET) ---"
	@mkdir -p $(BIN_DIR)
	$(CXX) -o $(TARGET) $(OBJS) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "--- Compiling $< ---"
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up
.PHONY: clean
clean:
	@echo "--- Cleaning up project files ---"
	@rm -rf $(OBJ_DIR) $(BIN_DIR)
	# To also clean the raylib library, uncomment the line below
	# @$(MAKE) -s -C $(LIB_DIR)/raylib/src clean

# Run the game
.PHONY: run
run: $(TARGET)
	@echo "--- Running Congested Pac-Man ---"
	./$(TARGET)

# Setup raylib submodule
.PHONY: setup
setup:
	@echo "--- Setting up Raylib submodule ---"
	git submodule add https://github.com/raysan5/raylib.git lib/raylib
	git submodule update --init --recursive
