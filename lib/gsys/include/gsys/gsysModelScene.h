#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include <environment/aglEnvObjBuffer.h>

namespace gsys {

class EffectModelDrawMgr;

/// A scene that manages the models of the game world.
class ModelScene {
public:
    /// The data needed to create a ModelScene.
    struct CreateArg {
        CreateArg();

        u32 mNumViews;                                     // 0x00
        sead::SafeString mName;                            // 0x08
        u64 mFlags;                                        // 0x18
        agl::env::EnvObjBuffer::AllocateArg mAllocateArg;  // 0x20
    };

    EffectModelDrawMgr* getEffectModelDrawMgr() const { return mEffectModelDrawMgr; }

    /// Number of views this scene is drawn for.
    u32 getNumViews() const { return mNumViews; }

    /// True once the scene has finished initializing.
    bool isPrepared() const { return (mFlags & 1) != 0; }
    f32 getFadeValue() const { return mFadeValue; }

private:
    u8 _0[0x108];                             // 0x00
    u32 mNumViews;                            // 0x108
    u8 _10c[0x3758 - 0x10c];                  // 0x10c
    EffectModelDrawMgr* mEffectModelDrawMgr;  // 0x3758
    u8 _3760[0x5d81 - 0x3760];                // 0x3760
    /// Scene state flags: bit 0 set once prepared, bit 5 set while a layer is bound.
    u8 mFlags;                  // 0x5d81
    u8 _5d82[0x5da4 - 0x5d82];  // 0x5d82
    f32 mFadeValue;             // 0x5da4
};

}  // namespace gsys
