#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class BaseProcHeapMgr {
    SEAD_SINGLETON_DISPOSER(BaseProcHeapMgr)
    BaseProcHeapMgr();
    virtual ~BaseProcHeapMgr();

public:
    sead::Heap* getHeap() const;
    void setHeap(sead::Heap* heap);

private:
    /* 0x28 */ sead::Heap* mHeap{};
    // Only ever zero-initialised by createInstance; no decompiled function reads or writes it.
    /* 0x30 */ u32 _30{};
};
KSYS_CHECK_SIZE_NX150(BaseProcHeapMgr, 0x38);

}  // namespace ksys::act
