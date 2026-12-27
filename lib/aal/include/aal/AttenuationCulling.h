#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace aal {

class AttenuationCullingReader;
class Curve;
class SpeakerBalanceUnifierArea;

/// A culling component: describes the distance at which a sound is culled.
class AttenuationCulling : public FixedNamedObj<32>, public sead::hostio::Node {
public:
    AttenuationCulling(const sead::SafeStringBase<char>& name);
    ~AttenuationCulling() override;

    void setupFromResourceReader(const AttenuationCullingReader& reader);

    /// Returns the culling gain for @a distance using this culling's curve (@a curve may be
    /// null).
    f32 calcCullingGain(f32 distance, Curve* curve) const;

    /// Returns the culling gain for @a distance using @a curve.
    static f32 calcCullingGainByCurve(f32 distance, Curve* curve);

    /// Returns the culling gain for @a distance given the distance at which culling starts
    /// (@a cullingDistance) and the width of the ramp (@a cullingMargin).
    static f32 calcCullingGain(f32 distance, f32 cullingDistance, f32 cullingMargin);

    f32 getCullingDistance() const { return mCullingDistance; }
    f32 getCullingMargin() const { return mCullingMargin; }
    bool isPriorityDownEnabled() const { return mPriorityDownEnabled; }

private:
    friend class SpeakerBalanceUnifierArea;

    /* 0x58 */ f32 mCullingDistance;
    /* 0x5c */ f32 mCullingMargin;
    /* 0x60 */ bool mPriorityDownEnabled;
    /* 0x61 */ u8 _61[0x07];
    /* 0x68 */ u64 _68;
    /* 0x70 */ u64 _70;
    /* 0x78 */ f32 mCullingStartDistance;
    /* 0x7c */ u8 _7c[0x04];
};
KSYS_CHECK_SIZE_NX150(AttenuationCulling, 0x80);

}  // namespace aal
