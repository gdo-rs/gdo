#include "level_hooks.h"
#include <Geode/Geode.hpp>
#include "common/logging/logger.h"
#include "mod/features/level/cleanup/unused_remover.h"
#include "mod/features/level/compression/level_compressor.h"
#include "mod/features/level/validation/level_validator.h"
#include "core/analysis/level_analyzer.h"
#include "core/analysis/gmd_parser.h"

using namespace geode::prelude;

namespace gdo::mod::hooks::level {

static bool installed_ = false;

// Geode hooks for level loading/saving

class $modify(GDOLevelHooks, LevelEditorLayer) {
    void onPlaytest() {
        GDO_LOG_INFO("Level playtest started");
        LevelEditorLayer::onPlaytest();
    }
};

class $modify(GDOLevelLoadHooks, GameManager) {
    void loadLevel(int levelID) {
        GDO_LOG_INFO("Loading level: " + std::to_string(levelID));
        
        auto& validator = gdo::mod::features::level::validation::LevelValidator::instance();
        // Validate on load
        
        GameManager::loadLevel(levelID);
    }
};

void install_hooks() {
    if (installed_) return;
    GDO_LOG_INFO("Installing level hooks");
    installed_ = true;
    GDO_LOG_INFO("Level hooks installed successfully");
}

void uninstall_hooks() {
    if (!installed_) return;
    GDO_LOG_INFO("Uninstalling level hooks");
    installed_ = false;
}

void onLevelLoad(const char* levelName) {
    GDO_LOG_INFO(std::string("Level loaded: ") + (levelName ? levelName : "unknown"));
    
    auto& validator = gdo::mod::features::level::validation::LevelValidator::instance();
    // Validate level on load
}

void onLevelSave() {
    GDO_LOG_INFO("Level saved");
    
    auto& compressor = gdo::mod::features::level::compression::LevelCompressor::instance();
    // Compress on save
}

void onObjectPlace(uint32_t objectId) {
    auto& updater = gdo::mod::features::physics::update::UpdateOptimizer::instance();
    updater.mark_dirty(objectId);
    (void)objectId;
}

} // namespace gdo::mod::hooks::level
