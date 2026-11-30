#include "EditorMode.h"

EditorMode::EditorMode(const std::string& modeName) : name(modeName) {}

std::string EditorMode::getName() const {
    return name;
}