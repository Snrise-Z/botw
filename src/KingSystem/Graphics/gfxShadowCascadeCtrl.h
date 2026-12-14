#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelScene.h>
#include <hostio/seadHostIONode.h>
#include <limits>
#include <math/seadMatrix.h>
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
        /// Light-space matrix for this cascade; its inverse is used to convert the bounds into
        /// clip space.
        sead::Matrix34f mMatrix;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Cascade, 0x48);

    gsys::ModelScene* mModelScene = nullptr;  // 0x08 (set by initialize())

    u8 mMode = 0;                          // 0x10
    u8 mCascadeCount = 2;                  // 0x11
    sead::TypedBitFlag<Flag, u16> mFlags;  // 0x12

    // Fixed tuning constants for the dynamic near/far calculation and cascade selection.
    // 0x14/0x24/0x34 are bound-extent thresholds used to derive the cascade shadow mask.
    f32 mCascadeExtentThreshold0;  // 0x14
    u8 _18[0x20 - 0x18];           // 0x18 (untouched)
    f32 mMinNearDist;              // 0x20
    f32 mCascadeExtentThreshold1;  // 0x24
    u8 _28[0x30 - 0x28];           // 0x28 (untouched)
    f32 mFarDistOffset;            // 0x30
    f32 mCascadeExtentThreshold2;  // 0x34
    u8 _38[0x40 - 0x38];           // 0x38 (untouched)
    f32 mFarExtendScale;           // 0x40
    // Shadow map resolutions indexed by the cascade count.
    u16 mShadowMapSizes[5];  // 0x44
    u16 _4e;                 // 0x4e (untouched)

    // Near/far plane distances used as a starting point for the dynamic near/far calculation.
    f32 mDistanceParams[6];  // 0x50

    // Shadow map resolution computed by the per-frame calculation.
    sead::Vector2i mShadowMapSize;  // 0x68
    // Default shadow map resolution set by the constructor.
    sead::Vector2i mShadowMapSizeDefault;  // 0x70
    f32 mFocusDist;                        // 0x78
    // Non-zero while the far-plane extension is growing; cleared once it has been applied.
    s32 mFarExtendRequest;  // 0x7c
    f32 mFarExtend;         // 0x80
    s32 mMaxCascadeLimit;   // 0x84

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
