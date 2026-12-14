#include "KingSystem/System/GameConfig.h"

#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>

namespace ksys {

GameConfig* GameConfig::sInstancePtr = nullptr;

GameConfig::FileWriteCallback::~FileWriteCallback() {
    if (mBuffer) {
        sead::HeapMgr::instance()->findContainHeap(mBuffer)->free(mBuffer);
        mBuffer = nullptr;
    }
}

GameConfig::GameConfig() {
    sInstancePtr = this;
    mSkipBymlSarcSizeCheck = true;
    _3d1 = false;
}

GameConfig::~GameConfig() {
    sInstancePtr = nullptr;
}

}  // namespace ksys
