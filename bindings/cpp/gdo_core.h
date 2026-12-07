#pragma once
#include <cstdint>
#include <cstddef>
extern "C" {
const char* gdo_version();
void gdo_init();
char* gdo_analyze_level_json(const char* input);
void gdo_free_string(char* s);
}
