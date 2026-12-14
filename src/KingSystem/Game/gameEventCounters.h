#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::game {

class EventCounterBase;

// TODO: incomplete. Only the singleton machinery and the destructor are decompiled so far.
class EventCounters {
    SEAD_SINGLETON_DISPOSER(EventCounters)
    EventCounters();
    virtual ~EventCounters();

public:
    /// Registers a counter on the first counter list. Returns whether the counter already existed.
    bool registerToDeathCounter(const sead::SafeString& actor_name,
                                const sead::SafeString& game_data_name, bool is_initialize_data);

    /// Registers a counter on the second counter list.
    bool registerToGetCounter(const sead::SafeString& actor_name,
                              const sead::SafeString& game_data_name, bool is_initialize_data);

private:
    sead::CriticalSection mCS;                    // 0x28
    sead::PtrArray<EventCounterBase> mCounters;   // 0x68
    sead::PtrArray<EventCounterBase> mCounters2;  // 0x78
    sead::Heap* mHeap = nullptr;                  // 0x88
};
KSYS_CHECK_SIZE_NX150(EventCounters, 0x90);

}  // namespace ksys::game
