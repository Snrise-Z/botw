#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class Event;
class Metadata;

/// Builds the event name and the event flow path for the active event.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* event_name,
                            sead::BufferedSafeString* flow_path);

// TODO
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    /// Arguments used to set up an event's BaseProcLinkForEvent.
    struct CallArg {
        sead::Matrix34f mTransform;  // 0x00
        u8 _30;                      // 0x30
        u8 _31;                      // 0x31
        u8 _32;                      // 0x32
        u8 _33;                      // 0x33
        const Metadata* mMetadata;   // 0x38
        void* _40;                   // 0x40
        act::Actor* mActor;          // 0x48
    };

    void init(sead::Heap* heap);

    Event* getActiveEvent() const;
    bool hasActiveEvent() const;

    sead::Heap* getEventHeap() const { return mEventHeap; }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);

private:
    u8 pad_20[0x1d178 - 0x20];
    sead::Heap* mEventHeap;
};

}  // namespace ksys::evt
