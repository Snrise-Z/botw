#pragma once

#include <basis/seadNew.h>
#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace gsys {

/// Manages a two-dimensional table of placement data. Each row belongs to one placement and the
/// columns select the effect data of the different effect categories.
template <typename T>
class EffectPlaceMentCallbackMgr {
public:
    EffectPlaceMentCallbackMgr(s32 numCategories, s32 capacity, sead::Heap* heap)
        : mNumCategories(0), mCapacity(0), mData(nullptr), mMaxNum(capacity) {
        T* data = new (heap, 8, std::nothrow) T[capacity * numCategories];
        if (data) {
            mNumCategories = numCategories;
            mCapacity = capacity;
            mData = data;
        }
        mNumPlacements[0] = mNumPlacements[1] = mNumPlacements[2] = 0;
    }

    virtual ~EffectPlaceMentCallbackMgr() {
        if (mData) {
            delete[] mData;
            mNumCategories = 0;
            mCapacity = 0;
            mData = nullptr;
        }
    }

    /// Forgets every placement that was registered so far.
    void clearPlacementData() { mNumPlacements[0] = mNumPlacements[1] = mNumPlacements[2] = 0; }

protected:
    /* 0x08 */ s32 mNumCategories;
    /* 0x0c */ s32 mCapacity;
    /* 0x10 */ T* mData;
    /// Number of placements registered for each effect category.
    /* 0x18 */ s32 mNumPlacements[3];
    /* 0x24 */ s32 mMaxNum;
};

}  // namespace gsys
