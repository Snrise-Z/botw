#pragma once

#include <heap/seadDisposer.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {
class ICamera;
}

namespace ksys::evt {

class Event;
class Metadata;

// TODO
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    void init(sead::Heap* heap);

    Event* getActiveEvent() const;
    bool hasActiveEvent() const;

    sead::Heap* getEventHeap() const { return mEventHeap; }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);

    uking::act::ICamera* getCamera() const { return mCamera; }
    bool isCameraSuspended() const { return mCameraSuspended; }

private:
    u8 _28[0x1d0d8];                         // 0x28
    uking::act::ICamera* mCamera = nullptr;  // 0x1d100
    u8 _1d108[0x10];                         // 0x1d108
    bool mCameraSuspended = false;           // 0x1d118
    u8 _1d119[0x1d180 - 0x1d119];            // 0x1d119
    sead::Heap* mEventHeap;                  // 0x1d180
};

}  // namespace ksys::evt
