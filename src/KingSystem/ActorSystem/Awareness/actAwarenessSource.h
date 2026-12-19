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

    // Virtuals inherited from the source's base class.

    /// Returns the effective value of the param with the given index: the stored value scaled by
    /// the per-param rate and the current weather. Returns 0 while the source is suspended.
    virtual f32 getParamValue(s32 index) const;

    /// @return whether the flag with the given index is set.
    // Not overridden by any modelled subclass; the AI code's direct calls must stay direct.
    virtual bool isFlagSet(s32 index) const final;

    /// @return the source's flag bits.
    virtual u16* getFlags() const;

    /// Writes the tracked actor's current position to @a out.
    /// @return whether the tracked actor is available.
    virtual bool getTargetPos(sead::Vector3f* out) const;

    /// Writes the tracked actor's current velocity to @a out.
    /// @return whether the tracked actor is available.
    virtual bool getTargetVel(sead::Vector3f* out) const;

    /// Stores @a value for the param with the given index, keeping the larger of the two.
    virtual void setParamValue(s32 index, f32 value);

    /// Sets or clears the flag with the given index in the source's flag word.
    virtual void setFlag(s32 index, bool value);

    /// Link to the tracked actor.
    BaseProcLink& getTargetLink() { return mTargetLink; }
    const BaseProcLink& getTargetLink() const { return mTargetLink; }

    /// Distance from the owning actor to the tracked actor.
    f32 getDistance() const { return mDistance; }

    /// How much the tracked actor scares the owning actor.
    f32 getTerrorLevel() const { return mTerrorLevel; }

    /// How aware the owning actor is of this source (higher means more aware).
    u32 getNoticeLevel() const { return mNoticeLevel; }

    const sead::Matrix34f& getMtx() const { return mMtx; }

    /// The position at which the tracked actor was last seen.
    const sead::Vector3f& getLastPos() const { return mLastPos; }

private:
    /* 0x08 */ BaseProcLink mTargetLink;
    /* 0x18 */ u8 _18[0x38 - 0x18];
    /* 0x38 */ u16 mFlags{};
    /* 0x3a */ u8 _3a[0x58 - 0x3a];
    /* 0x58 */ sead::Matrix34f mMtx;
    /* 0x88 */ sead::Vector3f mLastPos;
    /* 0x94 */ u8 _94[0xa0 - 0x94];
    /* 0xa0 */ u32 mNoticeLevel{};
    /* 0xa4 */ f32 mTerrorLevel{};
    /* 0xa8 */ f32 mDistance{};
    /* 0xac */ u8 _ac[0xb8 - 0xac];
};
KSYS_CHECK_SIZE_NX150(AwarenessSource, 0xb8);

}  // namespace ksys::act
