#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class EffectModelDrawMgr;

/// A scene that manages the models of the game world.
class ModelScene {
public:
    EffectModelDrawMgr* getEffectModelDrawMgr() const { return mEffectModelDrawMgr; }

    /// Number of views this scene is drawn for.
    u32 getNumViews() const { return mNumViews; }

private:
    u8 _0[0x108];                             // 0x00
    u32 mNumViews;                            // 0x108
    u8 _10c[0x3758 - 0x10c];                  // 0x10c
    EffectModelDrawMgr* mEffectModelDrawMgr;  // 0x3758
};

}  // namespace gsys
