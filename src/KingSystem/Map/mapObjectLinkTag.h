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
}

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
        _1 = 0x1,
        _2 = 0x2,
        /// NAnd/NOr: the game data flag state is inverted.
        IsNegated = 0x4,
        /// Whether the game data flag is currently set.
        IsFlagSet = 0x8,
        _10 = 0x10,
        _20 = 0x20,
        /// "NoChangeSignal": don't react to state changes of the watched links.
        NoChangeSignal = 0x40,
        _80 = 0x80,
        SaveFlagOnOffType1 = 0x100,
        SaveFlagOnOffType2 = 0x200,
        _400 = 0x400,
        _800 = 0x800,
        _1000 = 0x1000,
        _2000 = 0x2000,
        _4000 = 0x4000,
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

    /* 0x180 */ act::BaseProcJobHandlerT<LinkTag> mJobHandler{this, &LinkTag::calc};

    /// Bit set for every watched link that is currently triggered (up to 96 links).
    /* 0x1d0 */ u32 mTriggeredBits[3]{};
    /* 0x1dc */ Type mType = Type::And;
    /* 0x1dd */ u8 _1dd = 0xff;
    /* 0x1de */ bool _1de = false;
    /* 0x1df */ u8 _1df = 0xff;
    /* 0x1e0 */ Flags mFlags;
    /* 0x1e2 */ s8 mCount = 0;
    /* 0x1e3 */ u8 _1e3 = 0;
    /* 0x1e4 */ u32 mPrevFrame = 0;
    /* 0x1e8 */ u32 mFlagFrame = 0;
    /* 0x1ec */ sead::Atomic<u32> mJobTypeMask = 0;
    /* 0x1f0 */ u32 mHashId = 0;
    /* 0x1f8 */ MubinIter mIter;
    /* 0x208 */ Object* mObject = nullptr;
};
KSYS_CHECK_SIZE_NX150(LinkTag, 0x210);

}  // namespace ksys::map
