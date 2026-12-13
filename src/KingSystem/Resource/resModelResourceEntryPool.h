#pragma once

#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

/// Pool that the resource system allocates model resource entries from.
/// Only the part of the class that the resource manager touches is declared.
class ModelResourceEntryPool {
public:
    struct InitArg {
        s32 count;
        sead::Heap* heap;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x10);

    ModelResourceEntryPool();
    virtual ~ModelResourceEntryPool();

private:
    sead::CriticalSection mCriticalSection{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0x08
    void** _48 = nullptr;                                                            // 0x48
    s32 _50 = 0;                             // 0x50
    s32 _54 = 0;                             // 0x54
    s32 _58 = 0;                             // 0x58
};
KSYS_CHECK_SIZE_NX150(ModelResourceEntryPool, 0x60);

/// Creates the global model resource entry pool and initialises it with `arg` (0x7101200708).
/// This is a free function in the original; it is still undecompiled.
void initModelResourceEntryPool(const ModelResourceEntryPool::InitArg& arg);

}  // namespace ksys::res
