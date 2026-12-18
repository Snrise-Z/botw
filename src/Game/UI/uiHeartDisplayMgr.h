#pragma once

#include <basis/seadTypes.h>

namespace uking::ui {

/// Tracks the player's life and the heart display state. The class has not been decompiled yet;
/// only the fields that the heart gauges read are declared here.
class HeartDisplayMgr {
public:
    static HeartDisplayMgr* instance() { return sInstance; }

    u8 _0[0x68];     // 0x00
    s32 mLife;       // 0x68
    s32 mMaxLife;    // 0x6c
    u16 mAnimFlags;  // 0x70

private:
    static HeartDisplayMgr* sInstance;
};

}  // namespace uking::ui
