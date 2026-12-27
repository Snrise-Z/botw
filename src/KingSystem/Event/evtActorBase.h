#pragma once

#include <container/seadPtrArray.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtActorCreateArg.h"
#include "KingSystem/Event/evtActorSearchResult.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace evfl {
struct ResAction;
struct ResActor;
struct ResQuery;
}  // namespace evfl

namespace ksys::act {
class Actor;
class BaseProcHandle;
class InstParamPack;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}

namespace ksys::evt {

class ActionBase;
class ActorBinding;
class ActorManager;
class Query;

/// Base class for the actors that belong to an event.
///
/// Only the parts that are needed by the actor manager and event actions are modelled so far.
class ActorBase {
    SEAD_RTTI_BASE(ActorBase)

public:
    ActorBase(const ActorBinding* binding, ActorManager* manager, sead::Heap* heap);
    virtual ~ActorBase();

    const sead::SafeString& getActorName() const { return mName; }
    const sead::SafeString& getActorSubName() const { return mSubName; }
    const act::BaseProcLink& getProcLink() const { return mProcLink; }
    act::BaseProcLink& getProcLink() { return mProcLink; }
    ActorManager* getManager() const { return mManager; }

    /// Flags that control demo-specific behaviour for this actor.
    u32& demoFlags() { return mDemoFlags; }
    const char* getMessageId() const { return mMessageId; }
    void setMessageId(const char* message_id) { mMessageId = message_id; }
    const char* getASKeyName() const { return mASKeyName; }
    void setASKeyName(const char* askey_name) { mASKeyName = askey_name; }

    const evfl::ResActor* getResActor() const { return mResActor; }

    /// Returns the event action that was created from `action`, if there is one.
    ActionBase* getActionByName(const evfl::ResAction* action);

    /// Returns the completion status reported at the end of updateSetup().
    bool isSetupComplete() const;
    void sleepActor();
    bool areActionsFinished() const;

    virtual bool updateSetup();
    /// Removes the actor that this event actor is linked to, either by deleting it (for actors
    /// spawned by the event) or by putting it back to sleep (for borrowed world actors).
    virtual void removeActor(bool reset_physics, bool on_load);
    /// Finalises the removal started by removeActor().
    virtual bool isActorRemoved();
    virtual void restoreActorAfterEvent(bool reset_physics, bool on_load);
    virtual void prepareActorForEvent();
    virtual void play();
    /// Requests an actor with the given name, either reusing an owned horse/equipment or asking
    /// the actor creator to spawn it.
    virtual void requestCreateActor(const sead::SafeString& name, sead::Heap* heap,
                                    ActorCreateArg* arg, act::InstParamPack* params);
    /// Searches the world for the actor that this event actor refers to and writes the result to
    /// `out`. The generic search looks for the closest actor; subclasses can specialise it.
    virtual void findActorInWorld(ActorSearchResult* out);
    virtual void wakeUpActor();

private:
    void applyEventPlacement();

    act::BaseProcLink mProcLink;                // 0x08
    act::BaseProcHandle mProcHandle;            // 0x18
    sead::FixedSafeString<64> mName;            // 0x28
    sead::FixedSafeString<64> mSubName;         // 0x80
    s32 mState = 0;                             // 0xd8
    sead::Heap* mHeap;                          // 0xe0
    sead::PtrArray<ActionBase> mActions;        // 0xe8
    sead::PtrArray<Query> mQueries;             // 0xf8
    const evfl::ResActor* mResActor = nullptr;  // 0x108
    ActorManager* mManager = nullptr;           // 0x110
    sead::Matrix34f mRootMtx;                   // 0x118
    sead::Matrix34f mPreEventMtx;               // 0x148
    sead::Matrix34f mPlacementMtx;              // 0x178
    ksys::map::Object* mObject = nullptr;       // 0x1a8
    u8 _1b0 = 0;                                // 0x1b0
    u8 _1b1 = 0;                                // 0x1b1
    u8 _1b2 = 0;                                // 0x1b2
    u8 _1b3 = 0;                                // 0x1b3
    /// Set for actors whose setup is deferred to play(); play() re-enters the setup state
    /// while such an actor has no proc.
    bool mNeedsSetup = false;          // 0x1b4
    const char* mMessageId = nullptr;  // 0x1b8
    const char* mASKeyName = nullptr;  // 0x1c0
    u32 mFlags = 0;                    // 0x1c8
    u32 mDemoFlags;                    // 0x1cc
};
KSYS_CHECK_SIZE_NX150(ActorBase, 0x1d0);

}  // namespace ksys::evt
