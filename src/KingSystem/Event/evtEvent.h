#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <evfl/Param.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Event/evtEventFlowBase.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace al {
class ByamlIter;
}  // namespace al

namespace evfl {
class TimelineObj;
}  // namespace evfl

namespace ksys::evt {

class ActorManager;
class BaseProcLinkForEvent;
class Context;
class EventFlow;
class EventFlowControl;
class EventResource;

/// Represents a single invocation of an event flow.
class Event : public EventFlowBase {
    SEAD_RTTI_BASE(Event)

public:
    /// Arguments used to set up an event.
    ///
    /// The camera-related fields are filled in from the event info byaml by makeEventFlow().
    struct InitArg {
        sead::Heap* mHeap;                     // 0x00
        Context* mContext;                     // 0x08
        const char* mEventName;                // 0x10
        const char* mEntryPointName;           // 0x18
        s32 mMode;                             // 0x20
        s32 mModeOverride;                     // 0x24
        const char* mMovie;                    // 0x28
        const al::ByamlIter* mIter;            // 0x30
        bool mTextOnlyMovie;                   // 0x38
        bool mExistFadeIn;                     // 0x39
        bool mExistFlagControl;                // 0x3a
        bool mAutoSave;                        // 0x3b
        bool mExistGimmickReset;               // 0x3c
        bool mExistEnableCameraInput;          // 0x3d
        bool mExistDisableCameraInput;         // 0x3e
        bool mExistDisableUnequipInEvent;      // 0x3f
        bool mExistDisableUnliftInEvent;       // 0x40
        bool mExistDisableGetoffSunazInEvent;  // 0x41
        bool mDisableEventStartInterval;       // 0x42
        bool mExistEnableSquatInEvent;         // 0x43
        bool mIsPauseNonDemoMember;            // 0x44
        bool mIsHideNonDemoMember;             // 0x45
        bool mIsHideNonDemoMemberCharactor;    // 0x46
        u8 _47;                                // 0x47
        const char* mNextEvent;                // 0x48
        bool mUseMovie;                        // 0x50
        bool mDemoEvent;                       // 0x51
        bool mAsync;                           // 0x52
        bool mHasMovie;                        // 0x53
        bool mNotFoundMovie;                   // 0x54
        u8 mFadeInColor;                       // 0x55
        u8 mFadeOutColor;                      // 0x56
        u8 _57;                                // 0x57
        sead::Vector3f mInitCameraPos;         // 0x58
        sead::Vector3f mInitCameraAt;          // 0x64
        f32 mInitCameraFov;                    // 0x70
        sead::Vector3f mLastCameraPos;         // 0x74
        sead::Vector3f mLastCameraAt;          // 0x80
        sead::Vector3f mLastPlayerPos;         // 0x8c
        sead::Vector3f mLastPlayerDir;         // 0x98
        f32 mLastCameraFov;                    // 0xa4
        const char* mSpecialActorName;         // 0xa8
        sead::Vector3f mLastSpecialActorPos;   // 0xb0
        sead::Vector3f mLastSpecialActorDir;   // 0xbc
        bool mHasCameraData;                   // 0xc8
        u8 _c9[0xd0 - 0xc9];                   // 0xc9
        s32 mWaitFrame;                        // 0xd0
        bool mVanishMotorcycle;                // 0xd4
        bool mClothCenteredAtLocation;         // 0xd5
        u8 _d6[0xd8 - 0xd6];                   // 0xd6
    };

    Event(const InitArg& arg);
    virtual ~Event();

    enum class Flag : u64 {
        /// The event's actors have been allocated (set by setupActors()); the event flow owns the
        /// ActorManager afterwards, so the destructor does not delete it.
        ActorsAllocated = 0x1,
        /// The event flow and its resource have been taken over (set by acquireEventFlow()); the
        /// destructor only deletes the resource while this is unset.
        EventFlowAcquired = 0x2,
        _4 = 0x4,
        /// Cleared when the event is (re)initialised.
        IsPaused = 0x8,
        /// The event counts towards Manager::incrementAliveEventFlowCount().
        CountedAsAliveEventFlow = 0x100,
        /// Set when the event requested its own cancellation (see Manager::checkEventCancel()).
        CancelRequested = 0x2000,
        _400 = 0x400,
        _80000 = 0x80000,
        /// Set from InitArg::mExistGimmickReset (the event's "exist_gimmick_reset" flag); it
        /// makes the demo fader display the logo.
        ExistGimmickReset = 0x200000,
        /// Set from Event::InitArg::mIsPauseNonDemoMember; tells the event system to
        /// suspend non-demo actors while this event runs.
        PauseNonDemoMembers = 0x1000000,
        /// Set from Event::InitArg::mExistEnableSquatInEvent; tells the player actions that they
        /// may keep the crouching character form while the event runs.
        EnableSquatInEvent = 0x100000000,
        /// Set once the event metadata and resources have been initialised.
        IsInitialized = 0x20000000000,
        /// The event is the active event (initEventAndReport() was called with
        /// update_active_event).
        IsActiveEvent = 0x40000000000,
        /// Set from InitArg::mHasMovie; an event with a movie is not loaded as a simple child flow.
        HasMovie = 0x80000000000,
        /// The event activates awareness tracking while it runs.
        ActivatesAwareness = 0x400000000000,
    };

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }

    u64 getFlagsDirect() const { return mFlags.getDirect(); }
    void setFlagsDirect(u64 flags) { mFlags.setDirect(flags); }

    ActorManager* getActorManager() const { return mActorManager; }

    EventResource* getResource() const { return mResource; }

    /// Scene matrix that the camera system uses while a demo plays.
    const sead::Matrix34f& getSceneMtx() const { return mSceneMtx; }

    void setFlag4();
    void updateStatus();

    /// Returns whether the event's flow is currently playing.
    bool isPlaying();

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
    /// Optional cleanup hook run when the event is left; the default does nothing.
    virtual void leaveEvent();

public:
    virtual f32 getFrameCount();
    virtual s32 getEventFlowType();

protected:
    /// Returns the flow-specific object the event is built around; the default returns no object.
    virtual void* getEventObject();
    /// Handles an event tag/id reported by the flow; the default does nothing.
    virtual void handleEventTag(s32 tag);
    virtual void printStatus(sead::BufferedSafeString* out);
    /// Returns whether `obj` has been reached by the flow's timeline.
    virtual bool isFrameReached(const evfl::TimelineObj* obj);
    /// Initialises the concrete flow (e.g. builds the flowchart or timeline).
    virtual void initFlow();
    /// Updates the concrete flow once per frame.
    virtual void calcFlow();
    /// Starts the concrete flow (e.g. starts the movie or the flowchart).
    virtual void startFlow();
    /// Returns whether the concrete flow has finished.
    virtual bool isFlowFinished();
    /// Initialises the event resource for the concrete flow type.
    virtual void initResource();
    virtual void onPause();
    virtual void onResume();

public:
    /// Returns the object that implements the concrete event flow, if any.
    EventFlowControl* getFlowControl() const { return mFlowBase; }

private:
    friend class Context;

    EventFlowControl* mFlowBase = nullptr;                             // 0x100
    EventResource* mResource = nullptr;                                // 0x108
    ActorManager* mActorManager = nullptr;                             // 0x110
    Context* mContext = nullptr;                                       // 0x118
    u8* mMetaDataPackBuffer = nullptr;                                 // 0x120
    u8 mMetaDataPackStorage[0x18];                                     // 0x128
    u32 mMetaEntriesNum = 0;                                           // 0x140
    u32 mMetaEntriesCapacity = 0;                                      // 0x144
    evfl::ActionDoneHandler mActionDoneHandler1;                       // 0x148
    evfl::ActionDoneHandler mActionDoneHandler2;                       // 0x178
    evfl::ActionDoneHandler mActionDoneHandler3;                       // 0x1a8
    sead::Matrix34f mSceneMtx;                                         // 0x1d8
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

extern Event* sCurrentEvent;
extern EventFlow* sCurrentEventFlow;

/// Creates an event from the event info byaml and the given initialization arguments.
Event* makeEventFlow(Event*, sead::Heap* heap, const al::ByamlIter* iter,
                     const Event::InitArg& arg);

/// Looks up the event info byaml entry and creates an event from it.
Event* makeEventFlowByName(Event*, sead::Heap* heap, const sead::SafeString& flow_name,
                           const sead::SafeString& entry_point, const Event::InitArg& arg);

/// Returns a string describing the event that is currently being reported.
const char* getCurrentEventForReport();

}  // namespace ksys::evt
