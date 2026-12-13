#pragma once

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A single tracked actor that an actor is aware of. Instances are owned by an
/// AwarenessSourcePool and are only modelled up to the fields currently used.
class AwarenessSource {
    SEAD_RTTI_BASE(AwarenessSource)

public:
    virtual ~AwarenessSource();

    /// Link to the tracked actor.
    BaseProcLink& getTargetLink() { return mTargetLink; }
    const BaseProcLink& getTargetLink() const { return mTargetLink; }

    /// Distance from the owning actor to the tracked actor.
    f32 getDistance() const { return mDistance; }

    /// How much the tracked actor scares the owning actor.
    f32 getTerrorLevel() const { return mTerrorLevel; }

    /// The state reported by the awareness sensor.
    u32 getState() const { return mState; }

    const sead::Matrix34f& getMtx() const { return mMtx; }

private:
    /* 0x08 */ BaseProcLink mTargetLink;
    /* 0x18 */ u8 _18[0x58 - 0x18];
    /* 0x58 */ sead::Matrix34f mMtx;
    /* 0x88 */ u8 _88[0xa0 - 0x88];
    /// State reported by the awareness sensor; higher values are more urgent.
    /* 0xa0 */ u32 mState{};
    /* 0xa4 */ f32 mTerrorLevel{};
    /* 0xa8 */ f32 mDistance{};
    /* 0xac */ u8 _ac[0xb8 - 0xac];
};
KSYS_CHECK_SIZE_NX150(AwarenessSource, 0xb8);

}  // namespace ksys::act
