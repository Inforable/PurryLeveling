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
DATA_DIR   := data
INCLUDE_DIR:= include

# Target executable
CLI_BIN    := $(BIN_DIR)/game
SFML_BIN   := $(BIN_DIR)/game-sfml

# Source files
CLI_SRC := \
   $(SRC_DIR)/main.cpp \
   src/unit/character/Character.cpp \
   src/unit/character/Fighter.cpp \
   src/unit/character/Assassin.cpp \
   src/unit/character/Mage.cpp \
   src/unit/character/Berserker.cpp \
   src/unit/character/Necromancer.cpp \
   src/unit/Unit.cpp \
   src/inventory/Inventory.cpp \
   src/inventory/Equipment.cpp \
   src/skill/Skill.cpp \
   src/skill/SkillTree.cpp \
   src/skill/SkillTreeNode.cpp \
   src/effect/Effect.cpp \
   src/item/Item.cpp \
   src/unit/mob/Mob.cpp \
   src/unit/stats/Stats.cpp\
   src/battle/BattleManager.cpp 
SFML_SRC := \
    src/main_sfml.cpp \
    src/unit/character/Character.cpp \
    src/unit/character/Fighter.cpp \
    src/unit/character/Assassin.cpp \
    src/unit/character/Mage.cpp \
    src/unit/character/Berserker.cpp \
    src/unit/character/Necromancer.cpp \
    src/unit/Unit.cpp \
    src/inventory/Inventory.cpp \
    src/inventory/Equipment.cpp \
    src/skill/Skill.cpp \
    src/skill/SkillTree.cpp \
    src/skill/SkillTreeNode.cpp \
    src/effect/Effect.cpp \
    src/item/Item.cpp \
    src/unit/stats/Stats.cpp \
  	 src/unit/mob/Mob.cpp \
    src/battle/BattleManager.cpp |

# Object files
CLI_OBJ := $(patsubst src/%.cpp,obj/%.o,$(CLI_SRC))
SFML_OBJ := $(patsubst src/%.cpp,obj/%.o,$(SFML_SRC))

# Default: build both
all: directories cli sfml

# Build CLI version
cli: $(CLI_BIN)
$(CLI_BIN): $(CLI_OBJ)
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) $^ -o $@ $(SFML_LIBS)

# Build SFML version
sfml: directories $(SFML_BIN)
$(SFML_BIN): $(SFML_OBJ)
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) $^ -o $@ $(SFML_LIBS)

# Compile rules
$(OBJ_DIR)/%.o: src/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/character/%.o: src/character/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/unit/%.o: src/unit/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/inventory/%.o: src/inventory/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/skill/%.o: src/skill/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/effect/%.o: src/effect/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/stats/%.o: src/stats/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/item/%.o: src/item/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/mob/%.o: src/mob/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/battle/%.o: src/battle/%.cpp | directories
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create directories
directories:
	mkdir -p $(OBJ_DIR) \
             $(OBJ_DIR)/unit \
             $(OBJ_DIR)/unit/character \
             $(OBJ_DIR)/inventory \
             $(OBJ_DIR)/skill \
             $(OBJ_DIR)/effect \
             $(OBJ_DIR)/unit/stats \
			 $(OBJ_DIR)/item \
			 $(OBJ_DIR)/unit/mob \
            $(OBJ_DIR)/battle \
             $(BIN_DIR)

# Run targets
run: cli
	./$(CLI_BIN)

run_sfml: sfml
	./$(SFML_BIN)

# Clean up
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all cli sfml run run_sfml clean directories