#pragma once

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>

namespace ksys::evt {

/// The list of pending event links, with its node storage embedded at the end of the object.
///
/// This duplicates sead::ObjList instead of deriving from it because sead::ObjList<T> requires a
/// complete T, and BaseProcLinkForEvent cannot be completed here: its own header includes
/// evtManager.h, so evtManager.h cannot include it back. The layout matches an ObjList for a node
/// type whose embedded list node sits at offset 0x1c0.
class PendingEventList : public sead::ListImpl {
public:
    PendingEventList() = default;

    void setBuffer(s32 max_num) {
        mFreeList.setWork(mBuffer, cNodeSize, max_num);
        mMaxNum = max_num;
    }

    /// Destroys and unlinks every pending event.
    void clear();

    friend class Manager;

private:
    static constexpr s32 cNodeSize = 0x1d0;

    sead::FreeList mFreeList;   // 0x18
    s32 mMaxNum = 0;            // 0x28
    u8 mBuffer[0x100 * 0x1d0];  // 0x2c
};

}  // namespace ksys::evt
