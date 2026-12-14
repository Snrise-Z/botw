#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

namespace gsys {

class ModelUnit;

/// An object that can be bound to a model unit and updated from it (light rigs, etc.).
class IModelRigObj {
public:
    // TODO: the virtual interface has not been decompiled yet.

    /// Offset of the node used to link this object into a model unit's list.
    static constexpr size_t getListNodeOffset() { return offsetof(IModelRigObj, mListNode); }

    u8 _00[0x18];              // 0x00 (vtable and unmodelled state)
    sead::ListNode mListNode;  // 0x18
    void* mRig;                // 0x28
    s16 mBoneIndex;            // 0x30
    u16 _32;                   // 0x32
    u32 mFrame;                // 0x34
    u32 mFrame2;               // 0x38
    s16 mDrawFlags;            // 0x3c
    s16 mDrawFlags2;           // 0x3e
};

}  // namespace gsys
