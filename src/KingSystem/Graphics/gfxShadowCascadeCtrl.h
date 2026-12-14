#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelScene.h>
#include <hostio/seadHostIONode.h>
#include <limits>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Controls the cascade shadow map (manual near/far planes, split distances, ...).
class ShadowCascadeCtrl : public sead::hostio::Node {
public:
    enum class Flag : u16 {
        /// The near plane should be set manually instead of being computed.
        IsNearSetManual = 0x100,
        /// The far plane should be set manually instead of being computed.
        IsFarSetManual = 0x200,
    };

    ShadowCascadeCtrl();
    virtual ~ShadowCascadeCtrl();

    /// Bounds and per-cascade data. Only the bounds are initialised by the constructor.
    struct Cascade {
        /// Marks the bounds as undefined so that they get expanded as cascade geometry is added.
        void setUndef() {
            constexpr f32 cMax = std::numeric_limits<f32>::max();
            constexpr f32 cMin = std::numeric_limits<f32>::lowest();
            mMin = sead::Vector3f(cMax, cMax, cMax);
            mMax = sead::Vector3f(cMin, cMin, cMin);
        }

        sead::Vector3f mMin;  // 0x00
        sead::Vector3f mMax;  // 0x0c
        u8 _18[0x30];         // 0x18
    };

    gsys::ModelScene* mModelScene = nullptr;  // 0x08 (set by initialize())

    u8 mMode = 0;                          // 0x10
    u8 mCascadeCount = 2;                  // 0x11
    sead::TypedBitFlag<Flag, u16> mFlags;  // 0x12

    u8 _14[0x50 - 0x14];  // 0x14

    // Near/far plane distances used as a starting point for the dynamic near/far calculation.
    f32 mDistanceParams[6];  // 0x50

    u8 _68[0x70 - 0x68];  // 0x68 (written by the per-frame calculation)

    sead::Vector2i mShadowMapSize;  // 0x70
    f32 mFocusDist;                 // 0x78
    f32 mFocusDistExtra;            // 0x7c
    s32 mCascadeLimit;              // 0x80
    s32 mMaxCascadeLimit;           // 0x84

    Cascade mCascades[16];  // 0x88

    u8 mCascadeIndex;        // 0x508
    u8 mActiveCascadeCount;  // 0x509

    u8 _50a[0x50c - 0x50a];  // 0x50a

    // Per-cascade split parameters (near/far scale, bias, ...).
    f32 mSplitParams[12];  // 0x50c
    f32 mShadowBias;       // 0x53c
    f32 mManualNear;       // 0x540
    f32 mManualFar;        // 0x544
};
KSYS_CHECK_SIZE_NX150(ShadowCascadeCtrl, 0x548);

}  // namespace ksys::gfx
