#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActorBinding;
class EventFlowMgr;
class EventResource;

/// Event flow resource.
///
/// Unlike Event, EventFlow is not polymorphic, but its event name and entry point name live at
/// the same offsets as EventFlowBase's members.
// TODO
class EventFlow {
public:
    EventFlow();

    EventResource* getResource() const { return mResource; }

    /// Initializes the event flow and starts loading its resources.
    void init(bool arg);

    /// Sets up the event flow and allocates its (unloaded) EventResource.
    void initAndAllocResource(sead::Heap* heap, const sead::SafeString& name,
                              const sead::SafeString& entry_point, const al::ByamlIter& event_info);

    /// Loads the event flow's resources if it has an EventResource.
    bool loadEventResource(bool arg);

    /// Releases a reference to the event flow; the resources are unloaded once none are left.
    void unload(bool arg);

    void setState3();
    void setState4();

    /// Creates the actors referenced by the event flow and acquires their proc links.
    /// The actors are created on the event flow's heap if @a use_event_heap is set, and on the
    /// actor system's heap otherwise.
    /// @return whether all actors are ready.
    bool createActors(bool use_event_heap);
    /// Prepares the actor proc links used by the event flow.
    void prepareProcLinks();

    const sead::FixedSafeString<64>& getEventName() const { return mName; }
    const sead::FixedSafeString<128>& getEntryPointName() const { return mEntryPointName; }

private:
    friend class EventFlowMgr;

    /// A link to an actor used by the event flow, plus its (pending) creation handle.
    struct ProcLink {
        act::BaseProcLink link;      // 0x00
        act::BaseProcHandle handle;  // 0x10
        ActorBinding* binding;       // 0x20
        bool active;                 // 0x28
    };

    EventResource* mResource;                    // 0x00
    u32 mState;                                  // 0x08
    u32 mCounter;                                // 0x0c
    sead::FixedSafeString<64> mName;             // 0x10
    sead::FixedSafeString<128> mEntryPointName;  // 0x68
    sead::Heap* mHeap;                           // 0x100
    al::ByamlIter mEventInfo;                    // 0x108
    s32 mIndex;                                  // 0x118
    s32 mRefCount;                               // 0x11c
    bool mFlag;                                  // 0x120
    u32 : 32;                                    // 0x124 (padding)
    s32 mNumProcs;                               // 0x128
    ProcLink* mProcs;                            // 0x130
    sead::Vector2f mLastPlayerPos;               // 0x138
    sead::Vector2f mLastPlayerDir;               // 0x140
};
KSYS_CHECK_SIZE_NX150(EventFlow, 0x148);

}  // namespace ksys::evt
