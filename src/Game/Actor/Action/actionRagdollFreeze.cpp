#include "Game/Actor/Action/actionRagdollFreeze.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCRBOffsetUnit.h"
#include "Game/Actor/actCombatActor.h"

namespace uking::action {

RagdollFreeze::RagdollFreeze(const InitArg& arg) : Freeze(arg) {}

RagdollFreeze::~RagdollFreeze() = default;

bool RagdollFreeze::init_(sead::Heap* heap) {
    return Freeze::init_(heap);
}

// NON_MATCHING: the rows of the offset matrix are allocated to a different set of vector registers.
void RagdollFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    Freeze::enter_(params);

    auto* bone_handle = getCRBOffsetBoneHandleOrNull();
    if (!bone_handle)
        return;

    // Whether the actor lies on its back or on its front can be told from the pitch of its
    // forward axis: a downward tilt that is not fully upside down means it is on its back.
    const sead::Vector3f axis = mActor->getMtx().getBase(2);
    const f32 pitch = sead::Mathf::rad2deg(
        sead::Mathf::atan2(axis.y, sead::Mathf::sqrt(axis.x * axis.x + axis.z * axis.z)));

    const sead::Vector3f* offset =
        pitch > -180.0f && pitch < 0.0f ? mDownBackCtrlOffset_s : mDownFrontCtrlOffset_s;

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    mtx.setTranslation(*offset);
    bone_handle->getMtx() = mtx;
}

// NON_MATCHING: the final null check is lowered to a conditional move instead of a branch.
ksys::act::BoneHandle* RagdollFreeze::getCRBOffsetBoneHandleOrNull() {
    if (!mCRBOffsetUnit)
        return nullptr;

    auto* unit = sead::DynamicCast<uking::CRBOffsetUnit>(*mCRBOffsetUnit);
    if (!unit || unit->mRefCount < 1)
        return nullptr;

    if (auto* offset_unit = sead::DynamicCast<uking::CRBOffsetUnit>(*mCRBOffsetUnit))
        return &offset_unit->mBoneHandle;
    return nullptr;
}

void RagdollFreeze::leave_() {
    Freeze::leave_();
}

void RagdollFreeze::loadParams_() {
    Freeze::loadParams_();
    getStaticParam(&mDownFrontCtrlOffset_s, "DownFrontCtrlOffset");
    getStaticParam(&mDownBackCtrlOffset_s, "DownBackCtrlOffset");
}

void RagdollFreeze::calc_() {
    Freeze::calc_();

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        if (combat_actor->hasElementState(3))
            return;
    }

    setFinished();
}

}  // namespace uking::action
