# Compiler settings
CXX        := g++
CXXFLAGS   := -Wall -Wextra -std=c++17 -Iinclude

# SFML flags
SFML_CFLAGS:= $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system)
SFML_LIBS  := $(shell pkg-config --libs sfml-graphics sfml-window sfml-system)

# Directories
SRC_DIR    := src
OBJ_DIR    := obj
BIN_DIR    := bin

# Sources
CLI_SRC    := $(SRC_DIR)/main.cpp
SFML_SRC   := $(SRC_DIR)/main_sfml.cpp
TEXTBOX_SRC := $(SRC_DIR)/textbox/Textbox.cpp
DIALOGUE_SRC := $(SRC_DIR)/util/DialogueManager.cpp

# Objects
CLI_OBJ    := $(OBJ_DIR)/main.o
TEXTBOX_OBJ := $(OBJ_DIR)/Textbox.o
DIALOGUE_OBJ := $(OBJ_DIR)/DialogueManager.o
SFML_OBJ   := $(OBJ_DIR)/main_sfml.o $(TEXTBOX_OBJ) $(DIALOGUE_OBJ)

# Binaries
CLI_BIN    := $(BIN_DIR)/game
SFML_BIN   := $(BIN_DIR)/game-sfml

.PHONY: all cli sfml run run_sfml clean directories

# Default: build both
all: directories cli sfml

# Build CLI version
cli: $(CLI_BIN)
$(CLI_BIN): $(CLI_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Build SFML version
sfml: $(SFML_BIN)
$(SFML_BIN): $(SFML_OBJ)
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) $^ -o $@ $(SFML_LIBS)

# Compile rules
$(OBJ_DIR)/main.o: $(CLI_SRC) | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/main_sfml.o: $(SFML_SRC) | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

$(OBJ_DIR)/Textbox.o: $(TEXTBOX_SRC) | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

$(OBJ_DIR)/DialogueManager.o: $(DIALOGUE_SRC) | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

# Create directories
directories:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Run targets
run: cli
	./$(CLI_BIN)

run_sfml: sfml
	./$(SFML_BIN)

# Clean up
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)