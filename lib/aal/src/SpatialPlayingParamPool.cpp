#include "aal/SpatialPlayingParamPool.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

namespace aal {

SpatialPlayingParamPool::SpatialPlayingParamPool() : mSearchIndex(0) {}

SpatialPlayingParamPool::~SpatialPlayingParamPool() {
    finalize();
}

void SpatialPlayingParamPool::initialize(s32 num, sead::Heap* heap) {
    if (mArray.isBufferReady())
        return;

    mArray.allocBuffer(num, heap, 8);

    for (s32 i = 0; i < num; i++) {
        SpatialPlayingParam* param = new (heap, 8) SpatialPlayingParam();
        if (param != nullptr) {
            param->initialize(heap);
            mArray.pushBack(param);
        }
    }

    mSearchIndex = 0;
}

void SpatialPlayingParamPool::finalize() {
    if (!mArray.isBufferReady())
        return;

    for (s32 i = 0; i < mArray.size(); i++) {
        mArray.at(i)->finalize();
        delete mArray.at(i);
    }

    mArray.freeBuffer();
}

SpatialPlayingParam* SpatialPlayingParamPool::alloc() {
    if (!mArray.isBufferReady())
        return nullptr;

    const s32 num = mArray.size();

    mCriticalSection.lock();

    const s32 start = mSearchIndex;

    for (s32 i = start; i < num; i++) {
        if (!mArray.at(i)->mActive) {
            mSearchIndex = i + 1;
            if (mSearchIndex >= mArray.size())
                mSearchIndex = 0;
            SpatialPlayingParam* param = mArray.at(i);
            param->activate();
            mCriticalSection.unlock();
            return param;
        }
    }

    for (s32 i = 0; i < start; i++) {
        if (!mArray.at(i)->mActive) {
            mSearchIndex = i + 1;
            if (mSearchIndex >= mArray.size())
                mSearchIndex = 0;
            SpatialPlayingParam* param = mArray.at(i);
            param->activate();
            mCriticalSection.unlock();
            return param;
        }
    }

    mCriticalSection.unlock();
    return nullptr;
}

void SpatialPlayingParamPool::free(SpatialPlayingParam* param) {
    if (param == nullptr)
        return;
    if (!mArray.isBufferReady())
        return;

    mCriticalSection.lock();
    param->mActive = false;
    mCriticalSection.unlock();
}

}  // namespace aal
