#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorCreator;
class ActorDebug;
}  // namespace ksys::act

namespace ksys::map {

class Object;

/// An invisible actor that watches a group of map object links and reflects the
/// combined signal state onto the game data / linked actors.
class LinkTag : public act::BaseProc {
    SEAD_RTTI_OVERRIDE(LinkTag, act::BaseProc)
public:
    explicit LinkTag(const CreateArg& arg);
    ~LinkTag() override;

    static LinkTag* construct(const CreateArg& arg, sead::Heap* heap);

    /// Returns whether the link tag's object no longer has any actors left in its gen group.
    bool isObjectGenGroupDone() const;
    /// Requests deletion of the link tag and marks its object as created.
    void deleteAndMarkObjectCreated();

private:
    /// Determines how the states of the watched links are combined.
    enum class Type : s8 {
        /// True iff all of the watched links are triggered.
        And = 0,
        /// True iff at least one of the watched links is triggered.
        Or = 1,
        /// Inverted And: the game data flag stays off while all links are triggered.
        NAnd = 2,
        /// Inverted Or: the game data flag stays off while any link is triggered.
        NOr = 3,
        /// True iff the number of triggered links changed.
        XOr = 4,
        /// Stores the number of triggered links in the game data flag.
        Count = 5,
        /// Pulses the game data flag whenever all of the watched links are triggered.
        Pulse = 6,
        /// The link tag does not watch any links.
        None = 7,
    };

    enum Flag : u16 {
        /// Set once the tag has run its first calc; the link watchers only run while it is set.
        IsActivated = 0x1,
        /// Whether the watched object has an MtxCopyCreate link whose triggering link must be
        /// recorded (see mTriggeredLinkIndex); set by canWakeUp().
        TrackMtxCopyLink = 0x2,
        /// NAnd/NOr: the game data flag state is inverted.
        IsNegated = 0x4,
        /// Whether the game data flag is currently set.
        IsFlagSet = 0x8,
        /// Whether the watched links currently satisfy the link condition.
        Triggered = 0x10,
        /// The game data flag state read when the tag was initialised; used by tags that do not
        /// react to watched link state changes (NoChangeSignal).
        IsFlagSetSaved = 0x20,
        /// "NoChangeSignal": don't react to state changes of the watched links.
        NoChangeSignal = 0x40,
        /// Pending request to trigger the linked actors; cleared once they have been triggered.
        Pulse = 0x80,
        SaveFlagOnOffType1 = 0x100,
        SaveFlagOnOffType2 = 0x200,
        /// Whether the effective link state is on (the game data flag, taking IsNegated into
        /// account).
        IsOn = 0x400,
        /// Set on the frame the effective link state turns on.
        IsOnEdge = 0x800,
        /// Set when a flag change requires an extra job push; cleared after each calc.
        NeedsJobPush = 0x1000,
        /// Set when the number of triggered links changed; used by the pulse logic.
        CountChanged = 0x2000,
        /// Set for pulse link tags when they enter the calc job.
        IsPulse = 0x4000,
    };
    using Flags = sead::TypedBitFlag<Flag, u16>;

    void calc();
    void calcCount(bool changed);
    void calcPulse(bool changed);
    void calcOther(bool changed);

    bool isTriggered(ObjectLink* link, s32 index);
    void updateIsFlagSetFlag(bool is_flag_set, bool skip_link_update, bool changed);

    void triggerLinkedActors();
    void requestJobPush();

    bool shouldSkipJobPush_(act::JobType type) override;

    friend class act::ActorCreator;
    friend class act::ActorDebug;

    /* 0x180 */ act::BaseProcJobHandlerT<LinkTag> mJobHandler{this, &LinkTag::calc};

    /// Bit set for every watched link that is currently triggered (up to 96 links).
    /* 0x1d0 */ u32 mTriggeredBits[3]{};
    /* 0x1dc */ Type mType = Type::And;
    /// Number of job queues pushed by requestJobPush(), or 0xff when none.
    /* 0x1dd */ u8 mPushedJobQueueCount = 0xff;
    /* 0x1de */ bool mSkipCalc = false;
    /// Index of the MtxCopyCreate link recorded by isTriggered() while TrackMtxCopyLink is set.
    /* 0x1df */ u8 mTriggeredLinkIndex = 0xff;
    /* 0x1e0 */ Flags mFlags;
    /* 0x1e2 */ s8 mCount = 0;
    /// One-frame latch used to avoid re-applying a forced save flag change.
    /* 0x1e3 */ u8 mSaveFlagLatch = 0;
    /* 0x1e4 */ u32 mPrevFrame = 0;
    /* 0x1e8 */ u32 mFlagFrame = 0;
    /* 0x1ec */ sead::Atomic<u32> mJobTypeMask = 0;
    /* 0x1f0 */ u32 mHashId = 0;
    /* 0x1f8 */ MubinIter mIter;
    /* 0x208 */ Object* mObject = nullptr;
};
KSYS_CHECK_SIZE_NX150(LinkTag, 0x210);

}  // namespace ksys::map
