#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <evfl/Param.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::evt {

class ActorManager;
class BaseProcLinkForEvent;
class Context;

/// Builds a human readable description of the event that is currently being reported.
const char* getCurrentEventForReport();
class EventFlow;
class EventFlowBase;
class EventResource;

/// Represents a single invocation of an event flow.
class Event {
    SEAD_RTTI_BASE(Event)

public:
    virtual ~Event();

    enum class Flag : u64 {
        _1 = 0x1,
        _2 = 0x2,
        _4 = 0x4,
        _8 = 0x8,
        _100 = 0x100,
        _400 = 0x400,
        _80000 = 0x80000,
        _1000000 = 0x1000000,
        _20000000000 = 0x20000000000,
        _40000000000 = 0x40000000000,
        _80000000000 = 0x80000000000,
        _400000000000 = 0x400000000000,
    };

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }

    /// Returns the BaseProc link that belongs to the event.
    BaseProcLinkForEvent* getBaseProcLink() const;
    bool byte3FlagIsSet() const;

    void initNoPauseActors();
    void initEventAndReport(bool update_active_event);
    bool calc();
    void acquireEventFlow();
    void setupActors();
    void initActors();
    void init();
    void start();

    /// Returns whether the event is neither of type Movie nor without a path.
    bool isEventTypeNotMovieWithNoPath() const;

protected:
    // Virtual functions implemented by the concrete event flow classes.
    virtual void m4() = 0;
    virtual f32 getFrameCount() = 0;
    virtual s32 getEventFlowType() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void printStatus(sead::BufferedSafeString* out) = 0;
    virtual s32 m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual bool m14() = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;

private:
    /// Intrusive list node that tracks actors belonging to the event.
    struct EventList {
        EventList* mPrev = nullptr;  // 0x00
        EventList* mNext = nullptr;  // 0x08
        s32 mCount = 0;              // 0x10
        s32 _pad = 0;                // 0x14

        ~EventList() {
            mPrev->mNext = mNext;
            mNext->mPrev = mPrev;
            mPrev = this;
            mNext = this;
        }
    };
    static_assert(sizeof(EventList) == 0x18);

    sead::Heap* mHeap = nullptr;                                       // 0x08
    sead::FixedSafeString<64> mEventName;                              // 0x10
    sead::FixedSafeString<128> mEntryPointName;                        // 0x68
    EventFlowBase* mFlowBase = nullptr;                                // 0x100
    EventResource* mResource = nullptr;                                // 0x108
    ActorManager* mActorManager = nullptr;                             // 0x110
    Context* mContext = nullptr;                                       // 0x118
    void* _120 = nullptr;                                              // 0x120
    u8 mMetaDataPackStorage[0x18];                                     // 0x128
    u32 mMetaEntriesNum = 0;                                           // 0x140
    u32 mMetaEntriesCapacity = 0;                                      // 0x144
    EventList mList1;                                                  // 0x148
    s32 _160 = -1;                                                     // 0x160
    s32 _164 = -1;                                                     // 0x164
    u64 _168 = 0;                                                      // 0x168
    u8 _170 = 0;                                                       // 0x170
    u8 _171 = 1;                                                       // 0x171
    u8 _172[0x6];                                                      // 0x172
    EventList mList2;                                                  // 0x178
    s32 _190 = -1;                                                     // 0x190
    s32 _194 = -1;                                                     // 0x194
    u64 _198 = 0;                                                      // 0x198
    u8 _1a0 = 0;                                                       // 0x1a0
    u8 _1a1 = 1;                                                       // 0x1a1
    u8 _1a2[0x6];                                                      // 0x1a2
    EventList mList3;                                                  // 0x1a8
    s32 _1c0 = -1;                                                     // 0x1c0
    s32 _1c4 = -1;                                                     // 0x1c4
    u64 _1c8 = 0;                                                      // 0x1c8
    u8 _1d0 = 0;                                                       // 0x1d0
    u8 _1d1 = 1;                                                       // 0x1d1
    u8 _1d2[0x36];                                                     // 0x1d2
    s32 mEventType = 0;                                                // 0x208
    u32 _20c = 0;                                                      // 0x20c
    EventFlow* mEventFlow = nullptr;                                   // 0x210
    sead::FixedSafeString<32> mMoviePath;                              // 0x218
    s32 _250[0x13];                                                    // 0x250
    u32 _29c = 0;                                                      // 0x29c
    u32 _2a0 = 0;                                                      // 0x2a0
    s32 _2a4[7];                                                       // 0x2a4
    u8 _2c0 = 0;                                                       // 0x2c0
    u8 _2c1[0x7];                                                      // 0x2c1
    s32 mFrame = 0;                                                    // 0x2c8
    u32 _2cc = 0;                                                      // 0x2cc
    al::ByamlIter mDemoIter;                                           // 0x2d0
    u32 _2e0 = 0;                                                      // 0x2e0
    u32 _2e4 = 0;                                                      // 0x2e4
    res::Handle mHandle;                                               // 0x2e8
    u64 _338 = 0;                                                      // 0x338
    sead::TypedBitFlag<Flag> mFlags;                                   // 0x340
    sead::SafeArray<sead::FixedSafeString<64>, 8> mNoPauseActorNames;  // 0x348
    u32 _608 = 0;                                                      // 0x608
    u32 _60c = 0;                                                      // 0x60c
    u32 _610 = 0;                                                      // 0x610
    u32 _614 = 0;                                                      // 0x614
    u32 _618 = 0;                                                      // 0x618
    u32 _61c = 0;                                                      // 0x61c
};
KSYS_CHECK_SIZE_NX150(Event, 0x620);

}  // namespace ksys::evt
