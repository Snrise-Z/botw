#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Holds the offset between an actor and the point where its ragdoll settled; actions that freeze
/// or ragdoll an actor acquire one and store the offset in the bone handle's matrix.
class CRBOffsetUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(CRBOffsetUnit, AITreeVariableBase)
public:
    ~CRBOffsetUnit() override;

    /// Bone handle whose matrix holds the offset.
    /* 0x08 */ ksys::act::BoneHandle mBoneHandle;

private:
    // Fields not decompiled yet.
    /* 0xb0 */ u8 _b0;
    /* 0xb4 */ s32 _b4;

public:
    /// Number of actions that currently hold the unit.
    /* 0xb8 */ s32 mRefCount;
};
KSYS_CHECK_SIZE_NX150(CRBOffsetUnit, 0xc0);

}  // namespace uking
