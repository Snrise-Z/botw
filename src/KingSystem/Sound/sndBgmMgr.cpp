#include "KingSystem/Sound/sndBgmMgr.h"

#include <basis/seadNew.h>

#include "KingSystem/Sound/sndBgmEntryList.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndBgmPriorityList.h"
#include "KingSystem/Sound/sndBgmSLinkMgr.h"
#include "KingSystem/Sound/sndMusicDefinition.h"
#include "KingSystem/Sound/sndMusicInfoMgr.h"

namespace ksys::snd {

BgmMgr::BgmMgr() : mFader(0.0f) {
    mFreeList.setWork(mNodePool, 0x18, 16);
    mMaxNum = 16;
    mBgmSLinkMgr = nullptr;
    _248 = 0;
}

BgmMgr::~BgmMgr() {
    if (mBgmPriorityList) {
        delete mBgmPriorityList;
        mBgmPriorityList = nullptr;
    }
    if (mMusicInfoMgr) {
        delete mMusicInfoMgr;
        mMusicInfoMgr = nullptr;
    }
    if (mBgmSLinkMgr) {
        delete mBgmSLinkMgr;
        mBgmSLinkMgr = nullptr;
    }
    if (mBgmEntryList) {
        delete mBgmEntryList;
        mBgmEntryList = nullptr;
    }
    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
    mInstances.freeBuffer();
    mHandles.freeBuffer();
}

void BgmMgr::init(sead::Heap* heap, sead::Heap* heap2) {
    mWorkHeap = sead::ExpHeap::create(0x400, "BgmMgrWork", heap, 8,
                                      sead::Heap::cHeapDirection_Forward, true);
    mInstances.tryAllocBuffer(16, heap, 8);
    mHandles.tryAllocBuffer(16, heap, 8);
    registerBmscdefEntryFactory(heap);
    mBgmEntryList = new (heap, 8) BgmEntryList();
    mBgmEntryList->init(heap);
}

}  // namespace ksys::snd
