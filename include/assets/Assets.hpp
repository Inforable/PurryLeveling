#pragma once
#include <string>

namespace Assets
{
    // Torch
    inline const std::string TORCH_PNG = "assets/images/objects/torch/";
    inline std::string getTorchPath() { return TORCH_PNG; }

    // Flag
    inline const std::string FLAG_PNG = "assets/images/objects/flag/";
    inline std::string getFlagPath() { return FLAG_PNG; }

    // Peaks
    inline const std::string PEAKS_PNG = "assets/images/objects/peaks/";
    inline std::string getPeaksPath() { return PEAKS_PNG; }

    // Chest
    inline const std::string CHEST_PNG = "assets/images/objects/chest.png";
    inline const std::string CHEST_OPEN_PNG = "assets/images/objects/chest_open.png";
    inline std::string getChestPath() { return CHEST_PNG; }
    inline std::string getChestOpenPath() { return CHEST_OPEN_PNG; }

    // Regen
    inline const std::string REGEN_PNG = "assets/images/objects/regen.png";
    inline std::string getRegenPath() { return REGEN_PNG; }

    // Fighter idle sheet
    inline const std::string FIGHTER_IDLE_SHEET =
        "assets/images/unit/character/fighter/Soldier-Idle.png";
    inline std::string getFighterIdlePath() { return FIGHTER_IDLE_SHEET; }

    // Assassin idle sheet
    inline const std::string ASSASSIN_IDLE_SHEET =
        "assets/images/unit/character/assassin/Assassin-Idle.png";
    inline std::string getAssassinIdlePath() { return ASSASSIN_IDLE_SHEET; }

    // Mage idle sheet
    inline const std::string MAGE_IDLE_SHEET =
        "assets/images/unit/character/mage/Mage-Idle-2.png";
    inline std::string getMageIdlePath() { return MAGE_IDLE_SHEET; }

    // Necromancer idle sheet
    inline const std::string NECROMANCER_IDLE_SHEET =
        "assets/images/unit/character/fighter/Soldier-Idle.png";
    inline std::string getNecromancerIdlePath() { return NECROMANCER_IDLE_SHEET; }

    // Berseker idle sheet
    inline const std::string BERSERKER_IDLE_SHEET =
        "assets/images/unit/character/mage/Mage-Idle-2.png";
    inline std::string getBerserkerIdlePath() { return BERSERKER_IDLE_SHEET; }

    // Mob idle folder by name
    inline std::string getMobIdleFolder(const std::string &mobName)
    {
        return "assets/images/unit/mob/" + mobName + "/v2";
    }
    // Mob idle base filename
    inline std::string getMobIdleBase(const std::string &mobName)
    {
        return mobName + "_v2_";
    }

    // Torch shader
    inline const std::string TORCH_FRAG = "src/gui/shaders/torch.frag";
    inline std::string getTorchFrag() { return TORCH_FRAG; }
}