#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// Manages a two-dimensional table of placement data. Each row belongs to one placement and the
/// columns select the effect data of the different effect categories.
template <typename T>
class EffectPlaceMentCallbackMgr {
public:
    EffectPlaceMentCallbackMgr() = default;

    virtual ~EffectPlaceMentCallbackMgr() {
        if (mData) {
            delete[] mData;
            mNum = 0;
            mCapacity = 0;
            mData = nullptr;
        }
    }

private:
    /* 0x08 */ s32 mNum;
    /* 0x0c */ s32 mCapacity;
    /* 0x10 */ T* mData;
};

}  // namespace gsys
