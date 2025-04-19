# Makefile for C++ CLI Game

# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I include

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
DATA_DIR = data
INCLUDE_DIR = include

IMGUI_DIR = include/imgui
IMGUI_BACKEND = $(IMGUI_DIR)/backends
CXXFLAGS += -I$(IMGUI_DIR) -I$(IMGUI_BACKEND)

# Target executable
TARGET = $(BIN_DIR)/game

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.cpp) include/gui/texture_loader.cpp
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

IMGUI_SRCS = $(IMGUI_DIR)/imgui.cpp \
             $(IMGUI_DIR)/imgui_draw.cpp \
             $(IMGUI_DIR)/imgui_widgets.cpp \
             $(IMGUI_DIR)/imgui_tables.cpp \
             $(IMGUI_BACKEND)/imgui_impl_glfw.cpp \
             $(IMGUI_BACKEND)/imgui_impl_opengl3.cpp

LDFLAGS += -lglfw -lGL -lGLEW

# Main targets
all: directories $(TARGET)

# Create necessary directories
directories:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJS) $(IMGUI_SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# Compile source files into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the game
run: all
	$(TARGET)

# Clean up generated files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Rebuild everything from scratch
rebuild: clean all

.PHONY: all clean rebuild run directories