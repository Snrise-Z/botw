#include "KingSystem/Mii/miiNFPThread.h"

#include <cmath>

#include <basis/seadNew.h>
#include <nn/nfp/nfp.h>
#include <thread/seadMessageQueue.h>

namespace ksys::mii {

bool NFPThread::sDevicesListed = false;

// NON_MATCHING: the compiler merges the zeroing of the command queue with the two adjacent state
// fields into one larger clear, folds the floating-point absolute value differently, and schedules
// the member construction slightly differently. The code and all stores are otherwise identical.
NFPThread::NFPThread(sead::Heap* heap, s32 stack_size, s32 priority)
    : sead::Thread("NFP Thread", heap, priority, sead::MessageQueue::BlockType::NonBlocking,
                   0x7fffffff, stack_size, 0x20) {
    mState = 0;
    mFlags = 0;

    mTagData = new (heap) TagData();
    mAmiiboInfo = new (heap) AmiiboInfo();
    mApplicationArea = new (heap) ApplicationArea();

    u32* sinTable = new (heap) u32[64];
    for (u32 i = 0; i < 64; ++i) {
        f64 value = std::sin(static_cast<f64>(i + 1));
        if (value < 0.0)
            value = -value;
        sinTable[i] = static_cast<u32>(value * 4294967296.0);
    }
    mSinTable = sinTable;
    mTagName.clear();

    mSelectedDeviceIndex = -1;
    mCurrentDeviceId = -1;
    sDevicesListed = false;

    mListeners.initOffset(8);
    mObservers.initOffset(8);
}

NFPThread::~NFPThread() {
    if (nn::nfp::GetState() == nn::nfp::State_Initialized)
        quit();
}

}  // namespace ksys::mii
