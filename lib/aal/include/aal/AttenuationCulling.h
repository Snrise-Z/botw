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

    void setupFromResourceReader(const AttenuationCullingReader& reader);

    /// Returns the culling gain for @a distance using this culling's curve (@a curve may be
    /// null).
    f32 calcCullingGain(f32 distance, Curve* curve) const;

    /// Returns the culling gain for @a distance using @a curve.
    static f32 calcCullingGainByCurve(f32 distance, Curve* curve);

private:
    friend class SpeakerBalanceUnifierArea;

    /* 0x58 */ u8 _58[0x08];
    /* 0x60 */ bool mPriorityDownEnabled;
    /* 0x61 */ u8 _61[0x1f];
};
KSYS_CHECK_SIZE_NX150(AttenuationCulling, 0x80);

}  // namespace aal
