#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <cstddef>

namespace gsys {

class ModelUnit;

/// An object that can be bound to a model unit and updated from it (light rigs, etc.).
class IModelRigObj {
public:
    virtual void updateFromModel(ModelUnit* unit, u32 flags, f32 value) = 0;

    static constexpr s32 getListNodeOffset() { return offsetof(IModelRigObj, mModelNode); }

private:
    /// Links this object into the model unit's list, independently of the owning rig's list.
    sead::ListNode mModelNode;
};
static_assert(IModelRigObj::getListNodeOffset() == 0x8);
static_assert(sizeof(IModelRigObj) == 0x18);

}  // namespace gsys
