#include "level_validator.h"

namespace gdo::mod::features::level::validation {

LevelValidator& LevelValidator::instance() {
    static LevelValidator instance;
    return instance;
}

ValidationResult LevelValidator::validate(const std::string& levelData) {
    ValidationResult result{true, {}, {}};
    if (levelData.empty()) {
        result.valid = false;
        result.errors.push_back("Empty level data");
    }
    return result;
}

} // namespace gdo::mod::features::level::validation
