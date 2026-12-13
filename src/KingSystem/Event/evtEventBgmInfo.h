#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace al {
class ByamlIter;
}

namespace ksys::res {
class Handle;
}

namespace ksys::evt {

/// Holds the BGM names that are used by an event and registers them with the sound system.
class EventBgmInfo {
public:
    EventBgmInfo();
    virtual ~EventBgmInfo();

    /// Registers the BGM list `name` and loads all of the entries from `iter`.
    void init(const sead::SafeString& name, sead::Heap* heap, bool is_main,
              const al::ByamlIter& iter, res::Handle* handle);

    /// @return whether the BGM list and all of its entries are ready.
    bool finishLoad(const sead::SafeString& name);

private:
    sead::Buffer<sead::FixedSafeString<64>> mEntries;  // 0x08
    sead::FixedSafeString<64> mName;                   // 0x18
};
KSYS_CHECK_SIZE_NX150(EventBgmInfo, 0x70);

}  // namespace ksys::evt
