#pragma once

#include <basis/seadTypes.h>
#include <cstddef>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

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
class Curve;
class SpeakerBalanceUnifierArea;

/// A set of attenuation curves and components applied to a sound source at a given distance.
class Attenuator : public FixedNamedObj<32> {
public:
    /// Returns the curve for @a target, or the distance curve when @a target is out of range.
    Curve* getCurve(DistanceParamTarget target) const {
        s32 index = static_cast<s32>(target);
        // The original keeps the bounds check even for the constant targets used by the balance
        // code, so keep the index opaque to the optimiser.
        asm("" : "+m"(index));
        return mCurves[static_cast<u32>(index) < 5 ? index : 0];
    }

    /* 0x50 */ u8 _50[0x18];
    /* 0x68 */ Curve* mCurves[5];
    /* 0x90 */ u8 _90[0x08];
    /* 0x98 */ AttenuationCulling* mAttenuationCulling;
    /* 0xa0 */ bool mListenerDirectivityEnabled;
};
static_assert(offsetof(Attenuator, mCurves) == 0x68, "aal::Attenuator::mCurves offset mismatch");
static_assert(offsetof(Attenuator, mAttenuationCulling) == 0x98,
              "aal::Attenuator::mAttenuationCulling offset mismatch");
static_assert(offsetof(Attenuator, mListenerDirectivityEnabled) == 0xa0,
              "aal::Attenuator::mListenerDirectivityEnabled offset mismatch");

}  // namespace aal
