#pragma once
#include "modules/ModuleDocument.hpp"
#include "modules/ModuleView.hpp"

inline Document* makeModuleDocument(const QString& kind) {
    return new ModuleDocument(kind);
}