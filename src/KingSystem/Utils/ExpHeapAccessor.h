#pragma once

#include <basis/seadTypes.h>
#include <heap/seadExpHeap.h>

namespace ksys::util {

/// sead::ExpHeap keeps its use list protected; this view exposes its size.
/// The class adds no data members, so an ExpHeap may be viewed through it.
class ExpHeapAccessor : public sead::ExpHeap {
public:
    s32 getUseListSize() const { return mUseList.size(); }
};

inline s32 getUseListSize(const sead::ExpHeap* heap) {
    return static_cast<const ExpHeapAccessor*>(heap)->getUseListSize();
}

}  // namespace ksys::util
