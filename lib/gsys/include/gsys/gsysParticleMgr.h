#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace nn::vfx {
class Resource;
class System;

/// The NintendoSDK headers for `nn::vfx::System` and `nn::vfx::Resource` are only opaque byte
/// buffers in this tree, so the fields the game reads are declared here with their real offsets.
struct SystemLayout {
    /* 0x0000 */ u8 _0[0x90];
    /* 0x0090 */ Resource** mResources;
};

struct ResourceLayout {
    /* 0x0000 */ u8 _0[9];
    /* 0x0009 */ bool mIsValid;
};
}  // namespace nn::vfx

namespace gsys {

/// Manages the particles of every effect in the game.
///
/// Only the members used by the effect resource manager are modelled so far; the rest of the class
/// is not decompiled yet.
class ParticleMgr {
    SEAD_SINGLETON_DISPOSER(ParticleMgr)

public:
    ParticleMgr() = default;

    nn::vfx::System* getNnVfxSystem() const { return mNnVfxSystem; }

private:
    /* 0x0020 */ u8 _20[0x8];
    /* 0x0028 */ nn::vfx::System* mNnVfxSystem;
    /* 0x0030 */ u8 _30[0xd840 - 0x30];
};

}  // namespace gsys
