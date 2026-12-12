#include "KingSystem/System/GameConfig.h"

#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>

namespace ksys {

GameConfig::FileWriteCallback::~FileWriteCallback() {
    if (mBuffer) {
        sead::Heap* heap = sead::HeapMgr::instance()->findContainHeap(mBuffer);
        heap->free(mBuffer);
        mBuffer = nullptr;
    }
}

}  // namespace ksys
