# TMXLite (submodule in third_party)
TMX_INCLUDE := -Ithird_party/tmxlite/tmxlite/include
TMX_LIBDIR := "$(shell pwd)/third_party/tmxlite/tmxlite/build"
TMX_LDFLAGS := -L$(TMX_LIBDIR) -ltmxlite -Wl,-rpath=$(TMX_LIBDIR)

# Compiler settings
CXX        := g++
CXXFLAGS   := -Wall -Wextra -std=c++17 -Iinclude $(TMX_INCLUDE)

# SFML flags
SFML_CFLAGS:= $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system sfml-audio)
SFML_LIBS  := $(shell pkg-config --libs   sfml-graphics sfml-window sfml-system sfml-audio)

# Dirs
SRC_DIR    := src
OBJ_DIR    := obj
BIN_DIR    := bin

# Sources
# CLI_SRC    := $(SRC_DIR)/main.cpp
# SFML_SRC   := $(SRC_DIR)/main_sfml.cpp
# TEXTBOX_SRC := $(SRC_DIR)/textbox/Textbox.cpp
# DIALOGUE_SRC := $(SRC_DIR)/util/DialogueManager.cpp

# Objects
CLI_OBJ    := $(OBJ_DIR)/main.o
TEXTBOX_OBJ := $(OBJ_DIR)/Textbox.o
DIALOGUE_OBJ := $(OBJ_DIR)/DialogueManager.o
SFML_OBJ   := $(OBJ_DIR)/main_sfml.o $(TEXTBOX_OBJ) $(DIALOGUE_OBJ)

# Binaries
CLI_BIN    := $(BIN_DIR)/game
SFML_BIN   := $(BIN_DIR)/game-sfml

# Sources
CLI_SRC    := \
    $(SRC_DIR)/main.cpp \
    $(wildcard $(SRC_DIR)/unit/*.cpp)      \
    $(wildcard $(SRC_DIR)/unit/character/*.cpp) \
    $(wildcard $(SRC_DIR)/unit/mob/*.cpp) \
    $(wildcard $(SRC_DIR)/unit/stats/*.cpp) \
    $(wildcard $(SRC_DIR)/inventory/*.cpp) \
    $(wildcard $(SRC_DIR)/effect/*.cpp) \
    $(wildcard $(SRC_DIR)/effect/lasting/*.cpp) \
    $(wildcard $(SRC_DIR)/effect/instant/*.cpp) \
    $(wildcard $(SRC_DIR)/skill/*.cpp)  \
    $(wildcard $(SRC_DIR)/skill/skill/*.cpp)  \
    $(wildcard $(SRC_DIR)/skill/skillFactory/*.cpp)  \
    $(wildcard $(SRC_DIR)/item/*.cpp)  \
    $(wildcard $(SRC_DIR)/battle/*.cpp)  \
    $(wildcard $(SRC_DIR)/dungeon/*.cpp)  \
    $(wildcard $(SRC_DIR)/util/RandomHelper.cpp)  \
    

SFML_SRC   := \
    src/main_sfml.cpp          \
    src/gui/Dungeon_Ruins_GUI.cpp \
    $(wildcard $(SRC_DIR)/character/*.cpp) \
    $(wildcard $(SRC_DIR)/unit/*.cpp)      \
    $(wildcard $(SRC_DIR)/inventory/*.cpp) \
    $(wildcard $(SRC_DIR)/dungeon/*.cpp) \
    $(wildcard $(SRC_DIR)/skill/*.cpp)     \
    $(wildcard $(SRC_DIR)/effect/*.cpp) \
    $(wildcard $(SRC_DIR)/item/*.cpp)      \
    $(wildcard $(SRC_DIR)/mob/*.cpp)       \
    $(wildcard $(SRC_DIR)/state/*.cpp)	   \
    $(wildcard $(SRC_DIR)/shop/*.cpp)	   \
    $(wildcard $(SRC_DIR)/util/*.cpp)	   \
    $(wildcard $(SRC_DIR)/quest/*.cpp)     \
    $(wildcard $(SRC_DIR)/button/*.cpp)     \
    $(wildcard $(SRC_DIR)/textbox/*.cpp)	   \
    $(wildcard $(SRC_DIR)/gui/*.cpp)

# Objects
CLI_OBJ    := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(CLI_SRC))
SFML_OBJ   := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SFML_SRC))

.PHONY: all cli sfml run run_sfml clean directories

all: directories cli sfml

# CLI build
cli: $(CLI_BIN)
$(CLI_BIN): $(CLI_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# SFML GUI build
sfml: directories $(SFML_BIN)
$(SFML_BIN): $(SFML_OBJ)
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) $^ -o $@ $(SFML_LIBS) $(TMX_LDFLAGS)

# Compile rules
$(OBJ_DIR)/%.o: src/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/character/%.o: src/character/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/unit/%.o: src/unit/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/inventory/%.o: src/inventory/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/dungeon/%.o: src/dungeon/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/effect/%.o: src/effect/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/skill/%.o: src/skill/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/stats/%.o: src/stats/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/item/%.o: src/item/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/shop/%.o: src/shop/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/mob/%.o: src/mob/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/battle/%.o: src/battle/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/state/%.o: src/state/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/quest/%.o: src/quest/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/button/%.o: src/button/%.cpp | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

$(OBJ_DIR)/gui/%.o: src/gui/%.cpp | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

$(OBJ_DIR)/Textbox.o: $(TEXTBOX_SRC) | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

$(OBJ_DIR)/DialogueManager.o: $(DIALOGUE_SRC) | directories
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -c $< -o $@

# Create directories
# Create dirs
directories:
	mkdir -p $(OBJ_DIR) \
             $(OBJ_DIR)/unit \
             $(OBJ_DIR)/unit/character \
             $(OBJ_DIR)/unit/mob \
             $(OBJ_DIR)/unit/stats \
             $(OBJ_DIR)/inventory \
             $(OBJ_DIR)/dungeon \
             $(OBJ_DIR)/effect \
             $(OBJ_DIR)/effect/lasting \
             $(OBJ_DIR)/effect/instant \
             $(OBJ_DIR)/skill \
             $(OBJ_DIR)/skill/skill \
             $(OBJ_DIR)/skill/skillFactory \
             $(OBJ_DIR)/item \
             $(OBJ_DIR)/shop \
             $(OBJ_DIR)/util \
             $(OBJ_DIR)/quest \
             $(OBJ_DIR)/button \
             $(OBJ_DIR)/textbox \
             $(OBJ_DIR)/state \
             $(OBJ_DIR)/gui \
             $(OBJ_DIR)/effect \
             $(OBJ_DIR)/unit/stats \
			 $(OBJ_DIR)/item \
			 $(OBJ_DIR)/unit/mob \
            $(OBJ_DIR)/battle \
             $(BIN_DIR)

# Run
run: cli
	./$(CLI_BIN)

run_sfml: sfml
	./$(SFML_BIN)

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)