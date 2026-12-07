#pragma once
#include <string>
#include <vector>

namespace gdo::mod::features::level::validation {

struct ValidationResult {
    bool valid;
    std::vector<std::string> errors;
    std::vector<std::string> warnings;
};

class LevelValidator {
public:
    static LevelValidator& instance();
    ValidationResult validate(const std::string& levelData);

private:
    LevelValidator() = default;
};

} // namespace gdo::mod::features::level::validation
