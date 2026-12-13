#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// Creates the heap that UI resources are allocated from.
sead::Heap* createUiHeap(sead::Heap* parent);
/// Returns the heap UI resources are allocated from.
sead::Heap* getHeap();

/// Owns all of the game's UI screens and their resources.
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)

public:
    void init(sead::Heap* heap);
};

}  // namespace uking::ui
