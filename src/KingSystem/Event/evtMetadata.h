#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class OrderParam;
class BaseProcLinkForEvent;

class Metadata {
public:
    /// Selects the event types that an event may overlap with when it is requested.
    ///
    /// initFlags_() assigns one of these masks to each event type. The Talk group
    /// (Talk|TalkNear|TalkBackground) is shared by Talk, Near, EachFrame and Background; StepStart
    /// and Near share StepStart|Near; EachFrame and Background also include
    /// Timeline|EachFrame|Background; Background is every bit except Demo. The resulting value is
    /// also used as the event's dispatch priority.
    enum class Flag {
        Demo = 0x1,
        StepStart = 0x2,
        Timeline = 0x4,
        Near = 0x8,
        Talk = 0x10,
        EachFrame = 0x20,
        Background = 0x40,
        TalkNear = 0x80,
        TalkBackground = 0x100,

        DefaultFlags = Timeline | EachFrame | Background,
    };
    friend constexpr Flag operator|(Flag a, Flag b) { return Flag(u32(a) | u32(b)); }

    Metadata();
    Metadata(const char* event, const char* entry_point, const char* type = "");
    explicit Metadata(const char* event) : Metadata(event, event) {}
    virtual ~Metadata();

    Metadata(const Metadata& other) { *this = other; }
    Metadata& operator=(const Metadata& other);

    void init(const char* event, const char* entry_point, const char* type = "");
    void reset();

    act::Actor* getCurrentActor() const { return mCurrentActor; }
    void setCurrentActor(act::Actor* actor) { mCurrentActor = actor; }

    bool isSetNoDeleteCurrentActor() const { return mSetNoDeleteCurrentActor; }
    bool isSkipIsStartableAirCheck() const { return mSkipIsStartableAirCheck; }
    void setSkipIsStartableAirCheck(bool value) { mSkipIsStartableAirCheck = value; }
    bool isForceNoChild() const { return mForceNoChild; }
    bool isForceStart() const { return mIsForceStart; }
    void setForceStart(bool value) { mIsForceStart = value; }
    void* getUserData() const { return mUserData; }
    u32 getUserDataId() const { return mUserDataId; }
    int getEventStartWaitFrame() const { return mEventStartWaitFrame; }
    const sead::SafeString& getEventName() const { return mEventName; }
    const sead::SafeString& getEntryPointName() const { return mEntryPointName; }
    const sead::SafeString& getType() const { return mType; }
    const sead::TypedBitFlag<Flag>& getFlags() const { return mFlags; }
    OrderParam* getOrderParam() const { return mOrderParam; }
    bool isAsync() const { return mIsAsync; }

private:
    friend class BaseProcLinkForEvent;

    void initOrderParam_();
    void initFlags_();
    void doAssign_(const Metadata& other);

    act::Actor* mCurrentActor;      // 0x08
    bool mSetNoDeleteCurrentActor;  // 0x10
    bool mSkipIsStartableAirCheck;  // 0x11
    bool mForceNoChild;             // 0x12
    /// Set together with mSkipIsStartableAirCheck by the generic event-call helpers.
    bool mIsForceStart;  // 0x13
    /// Caller-provided payload; only copied around in the decompiled code so far.
    void* mUserData;                                       // 0x18
    u32 mUserDataId;                                       // 0x20
    int mEventStartWaitFrame;                              // 0x24
    sead::FixedSafeString<64> mEventName;                  // 0x28
    sead::FixedSafeString<128> mEntryPointName;            // 0x80
    sead::FixedSafeString<16> mType;                       // 0x118
    sead::TypedBitFlag<Flag> mFlags = Flag::DefaultFlags;  // 0x140
    OrderParam* mOrderParam{};                             // 0x148
    bool mIsAsync;                                         // 0x150
};
KSYS_CHECK_SIZE_NX150(Metadata, 0x158);

}  // namespace ksys::evt
