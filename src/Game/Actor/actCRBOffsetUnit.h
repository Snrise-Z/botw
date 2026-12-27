#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// Holds the offset between an actor and the point where its ragdoll settled; actions that freeze
/// or ragdoll an actor acquire one and store the offset in the bone handle's matrix.
class CRBOffsetUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(CRBOffsetUnit, AITreeVariableBase)
public:
    ~CRBOffsetUnit() override;

    void initBoneHandle(const char* name) {
        if (mFlags & BoneHandleInitialized)
            return;

        mBoneHandle.setName(name);
        mBoneHandle.getMtx() = sead::Matrix34f::ident;
        mBoneBindCount = 0;
        mFlags |= BoneHandleInitialized;
    }

    /// Bone handle whose matrix holds the offset.
    ksys::act::BoneHandle mBoneHandle;

private:
    enum Flag : u8 { BoneHandleInitialized = 1 };
    u8 mFlags{};
    /// Active bindings of the bone handle, independent of ownership of the unit.
    s32 mBoneBindCount{};

public:
    /// Number of actions that currently hold the unit.
    s32 mRefCount{};
};
KSYS_CHECK_SIZE_NX150(CRBOffsetUnit, 0xc0);

namespace action {

/// Acquires a reference to the unit in the AI tree variable, creating it if the cell is empty.
/// On success, @a out points to the shared cell, not to a copy of the unit pointer.
bool acquireCRBOffsetUnit(AITreeVariableBase*** out, sead::Heap* heap, void* cell);

}  // namespace action

}  // namespace uking
