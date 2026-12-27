#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/InteriorType.h"
#include "aal/NamedObj.h"
#include "aal/SpeakerChannel.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// A virtual speaker arrangement of a room. The concrete layouts derive from this class and
/// describe the speaker angles the balance calculator interpolates between.
class Interior : public NamedObj, public sead::hostio::Node {
public:
    /// Allocates and constructs the interior of the given @a type.
    static Interior* create(InteriorType type, sead::Heap* heap);

    /// Sets the room size in metres and updates the speaker balance unifiers.
    void setInteriorSize(f32 size);

    /// Returns the room size converted to an in-game world-unit length.
    f32 getInteriorSizeAsInGameLength() const;

    /// Returns the angle index of @a channel, negative for channels on the left.
    s32 getSpeakerChannelAngleIdx(SpeakerChannel channel) const;

    /// Returns the angle of the front speakers in radians.
    f32 getFrontSpeakerAngle() const;

    /// Returns the angle of the rear speakers in radians.
    f32 getRearSpeakerAngle() const;

    /// Sets the gain applied to the rear speakers, clamped to [0, 1].
    void setRearSpeakerGain(f32 gain);

    virtual bool hasCenter() const = 0;
    virtual bool hasLFE() const = 0;
    virtual bool hasRear() const = 0;

protected:
    friend class SpeakerBalanceCalculator;
    friend class SpeakerBalanceUnifierArea;
    friend class UnifierSpeakerBalanceTable;

    Interior() : mInteriorSize(1.0f), mSpread(0.0f), mRearSpeakerGain(1.0f) {}

    /* 0x20 */ f32 mInteriorSize;
    /* 0x24 */ f32
        mSpread;  // pushes the balance towards an even spread (0 for all built-in layouts)
    /* 0x28 */ f32 mRearSpeakerGain;
    /* 0x2c */ u32 mFrontSpeakerAngleIdx;
    /* 0x30 */ u32 mRearSpeakerAngleIdx;
    /* 0x34 */ u32 mSpeakerAngleIdx[5];
};
KSYS_CHECK_SIZE_NX150(Interior, 0x48);

}  // namespace aal
