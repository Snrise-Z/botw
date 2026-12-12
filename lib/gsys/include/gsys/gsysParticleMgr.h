#pragma once

#include <heap/seadDisposer.h>

namespace gsys {

/// Manages the particles of every effect in the game.
///
/// Only the singleton accessor is needed so far; the rest of the class (and its layout) is not
/// decompiled yet.
class ParticleMgr {
    SEAD_SINGLETON_DISPOSER(ParticleMgr)

public:
    ParticleMgr() = default;
};

}  // namespace gsys
