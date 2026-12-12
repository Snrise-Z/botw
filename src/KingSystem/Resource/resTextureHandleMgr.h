#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class TaskThread;
}

namespace ksys::res {

class ArchiveWork;
class CompactedHeap;
class Counter;

// TODO: very incomplete
class TextureHandleMgr {
public:
    struct InitArg {
        sead::Heap* heap;
        CompactedHeap* compacted_heap;
        Counter* counter;
        TaskThread* movable_memory_thread;
        /// Capacity used to size the manager's internal arrays.
        u32 capacity;
        void* root_data1;
        void* root_data2;
        /// Cleared when the owning task is destroyed.
        void* instance_ptr_clearer;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x40);

    TextureHandleMgr();
    virtual ~TextureHandleMgr();

    bool init(const InitArg& arg);

    void preCalc();
    void calc();

    ArchiveWork* getArchiveWork() const;
    void clearAllCache();

private:
    u8 _8[0xd70];
};
KSYS_CHECK_SIZE_NX150(TextureHandleMgr, 0xd78);

}  // namespace ksys::res
