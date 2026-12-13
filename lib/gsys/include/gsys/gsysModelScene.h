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

    /// TODO: name these once ModelScene is decompiled.
    bool isPrepared() const { return (_5d81 & 1) != 0; }
    f32 getFadeValue() const { return _5da4; }

private:
    u8 _0[0x108];                             // 0x00
    u32 mNumViews;                            // 0x108
    u8 _10c[0x3758 - 0x10c];                  // 0x10c
    EffectModelDrawMgr* mEffectModelDrawMgr;  // 0x3758
    u8 _3760[0x5d81 - 0x3760];                // 0x3760
    u8 _5d81;                                 // 0x5d81
    u8 _5d82[0x5da4 - 0x5d82];                // 0x5d82
    f32 _5da4;                                // 0x5da4
};

}  // namespace gsys
