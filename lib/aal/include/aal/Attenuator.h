#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace sead {
class Heap;
}

namespace aal {

/// The parameters an attenuator can hold an attenuation curve for.
enum class DistanceParamTarget : s32 {
    Distance = 0,
    EnvFx = 1,
    Filter = 2,
    Spread = 3,
    Priority = 4,
};

class AttenuationCulling;
class AttenuationDirectivity;
class AttenuatorReader;
class Curve;

/// A set of attenuation curves and components applied to a sound source at a given distance.
class Attenuator : public FixedNamedObj<32>, public sead::hostio::Node {
public:
    static Attenuator* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    Attenuator(const sead::SafeStringBase<char>& name);
    ~Attenuator() override;

    bool initialize(sead::Heap* heap);
    void destroy();
    void finalize();

    void setCurve(DistanceParamTarget target, Curve* curve);
    void setAttenuationDirectivity(AttenuationDirectivity* directivity);
    void setAttenuationCulling(AttenuationCulling* culling);
    void setupFromResourceReader(const AttenuatorReader& reader);
    void solveNameToInstance();
    void solveCurveNameToInstance_(DistanceParamTarget target);
    const sead::SafeStringBase<char>& getCurveName(DistanceParamTarget target) const;

    /// Returns the curve for @a target, or the distance curve when @a target is out of range.
    Curve* getCurve(DistanceParamTarget target) const {
        s32 index = static_cast<s32>(target);
        // The original keeps the bounds check even for the constant targets used by the balance
        // code, so keep the index opaque to the optimiser.
        asm("" : "+m"(index));
        return mCurves[static_cast<u32>(index) < 5 ? index : 0];
    }

    /* 0x58 */ u64 _58;
    /* 0x60 */ u64 _60;
    /* 0x68 */ Curve* mCurves[5];
    /* 0x90 */ AttenuationDirectivity* mAttenuationDirectivity;
    /* 0x98 */ AttenuationCulling* mAttenuationCulling;
    /* 0xa0 */ bool mListenerDirectivityEnabled;
    /* 0xa1 */ bool mOcclusionEnabled;
    /* 0xa2 */ u8 _a2[0x06];
    /* 0xa8 */ sead::FixedSafeString<32>* mCurveNames[5];
    /* 0xd0 */ sead::FixedSafeString<32>* mDirectivityName;
    /* 0xd8 */ sead::FixedSafeString<32>* mCullingName;
    /* 0xe0 */ s32 mCurveIndices[5];
    /* 0xf4 */ s32 mDirectivityIndex;
    /* 0xf8 */ s32 mCullingIndex;
    /* 0xfc */ u16 _fc;
    /* 0x100 */ f32 mGraphRange;
    /* 0x104 */ f32 mGraphPosX;
    /* 0x108 */ f32 mGraphPosY;
    /* 0x10c */ f32 mGraphWidth;
    /* 0x110 */ f32 mGraphHeight;
    /* 0x114 */ f32 mGraphGridX;
    /* 0x118 */ f32 mGraphGridY;
    /* 0x11c */ s32 mGraphSampleCount;
    /* 0x120 */ f32 mGraphMarkerRadius;
    /* 0x124 */ sead::Color4f mGraphTextColor;
    /* 0x134 */ sead::Color4f mGraphBackgroundColor;
    /* 0x144 */ f32 mGraphMarkerDistance;
    /* 0x148 */ f32 mGraphCullingDistance;
    /* 0x14c */ f32 mGraphCullingMargin;
    /* 0x150 */ bool mGraphDrawBackground;
    /* 0x151 */ bool mGraphDrawCurve;
    /* 0x152 */ bool mGraphDrawText;
    /* 0x153 */ u8 _153[0x05];

private:
    /// Clamps @a index to a valid index into the curve arrays.
    s32 clampIndex_(s32 index) const { return static_cast<u32>(index) < 5 ? index : 0; }
};
KSYS_CHECK_SIZE_NX150(Attenuator, 0x158);

static_assert(offsetof(Attenuator, mCurves) == 0x68, "aal::Attenuator::mCurves offset mismatch");
static_assert(offsetof(Attenuator, mAttenuationCulling) == 0x98,
              "aal::Attenuator::mAttenuationCulling offset mismatch");
static_assert(offsetof(Attenuator, mListenerDirectivityEnabled) == 0xa0,
              "aal::Attenuator::mListenerDirectivityEnabled offset mismatch");

}  // namespace aal
