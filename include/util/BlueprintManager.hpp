#ifndef BLUEPRINT_MANAGER_HPP
#define BLUEPRINT_MANAGER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include "dungeon/ChamberBlueprint.hpp"

/// Manages loading & access to all your mission blueprints.
class BlueprintManager {
public:
    /// Singleton access (or you can just stack one in your app).
    static BlueprintManager& instance();

    /// Load a single mission blueprint from disk.
    /// @param missionId   user‐defined ID (e.g. 1 for mission1.json)
    /// @param filePath    path to JSON file
    /// @returns true on success, false on I/O or parse error
    bool loadMissionBlueprint(int missionId, std::string const& filePath);

    /// Bulk‐load all missions (call once at startup).
    /// You can hard‐code your mission→file mapping here.
    void loadAll();

    /// Retrieve the blueprint vector for a mission.
    /// Throws std::out_of_range if missionId not loaded.
    const std::vector<ChamberBlueprint>& getBlueprint(int missionId) const;

private:
    BlueprintManager() = default;
    std::unordered_map<int, std::vector<ChamberBlueprint>> blueprints_;
};

#endif