#pragma once

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>

namespace ksys::evt {

/// The list of pending event links. Its layout matches sead::ObjList for a node type whose
/// embedded list node is at offset 0x1c0.
class PendingEventList : public sead::ListImpl {
public:
    PendingEventList() = default;

    void setBuffer(s32 max_num, void* buf) {
        mFreeList.setWork(buf, cNodeSize, max_num);
        mMaxNum = max_num;
    }

    /// Destroys and unlinks every pending event.
    void clear();

private:
    static constexpr s32 cNodeSize = 0x1d0;

    sead::FreeList mFreeList;  // 0x18
    s32 mMaxNum = 0;           // 0x28
};

}  // namespace ksys::evt
