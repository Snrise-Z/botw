#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class AwarenessSource;

/// Holds the awareness source that represents the actor's own awareness state.
///
/// The holder is the first thing the awareness system looks up on an actor; only the virtuals
/// used by the AI code are modelled so far.
class AwarenessSourceHolder {
    SEAD_RTTI_BASE(AwarenessSourceHolder)
public:
    virtual ~AwarenessSourceHolder();

    // Virtuals inherited from the holder's base class. They forward to the awareness source owned
    // by this holder.

    /// @return the flag bits of the held awareness source.
    virtual u16 getFlags() const;

    /// Resets the held awareness source.
    virtual void reset();

    /// Updates the held awareness source for @a actor.
    virtual void calc(Actor* actor);

    /// Empty hook that the actor's Calc1 job calls on the holder right after calc(). The original
    /// body only returns, so the name is inferred from that call site.
    void postCalc(Actor* actor);

    /// Resets the params of the held awareness source.
    virtual void resetParams();

    /// Returns the awareness source owned by this holder.
    virtual AwarenessSource* getSource();

    /// Keep the highest level, but include every emitter's target flags.
    void emitInterest(s32 level, bool target_npc) {
        if (mInterestLevel < level)
            mInterestLevel = level;
        mInterestTargetFlags |= u32(target_npc);
    }

private:
    /* 0x08 */ BaseProcLink _8;
    // Only the following fields of the embedded source are modelled here.
    u8 _18[0x5c - 0x18];
    /* 0x5c */ u32 mInterestTargetFlags{};
    /* 0x60 */ s32 mInterestLevel{};
    /* 0x64 */ f32 mSensorRadius{-1.0f};

public:
    /// Set while the actor is frozen solid; suspends the actor's awareness.
    /* 0x68 */ bool mIsFrozen{};
};
KSYS_CHECK_SIZE_NX150(AwarenessSourceHolder, 0x70);

}  // namespace ksys::act
