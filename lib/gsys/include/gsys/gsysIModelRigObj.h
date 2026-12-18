#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

namespace gsys {

class ModelUnit;

/// An object that can be bound to a model unit and updated from it (light rigs, etc.).
class IModelRigObj {
public:
    /// Recomputes this object's light parameters from the state of the model unit it is bound to.
    virtual void updateFromModel(ModelUnit* unit, u32 flags, f32 value) = 0;

    u8 _08[0x10];              // 0x08
    sead::ListNode mListNode;  // 0x18
    void* mRig;                // 0x28
    s16 mModelUnitIndex;       // 0x30
    u16 _32;                   // 0x32
    u32 mFrame;                // 0x34
    u32 mFrame2;               // 0x38
    s16 mDrawFlags;            // 0x3c
    s16 mDrawFlags2;           // 0x3e

    static constexpr s32 getListNodeOffset() { return offsetof(IModelRigObj, mListNode); }
};

}  // namespace gsys
