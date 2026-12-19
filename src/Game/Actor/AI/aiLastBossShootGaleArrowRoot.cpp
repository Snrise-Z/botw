#include "Game/Actor/AI/aiLastBossShootGaleArrowRoot.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitUtil.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// Rotation applied to the direction from the boss's wrist at which the gale arrow is spawned.
// The original stores it as a writable global that is never written, so it is always a
// 180-degree rotation about Y.
static sead::Vector3f sArrowRotate(0.0f, sead::Mathf::pi(), 0.0f);

LastBossShootGaleArrowRoot::LastBossShootGaleArrowRoot(const InitArg& arg)
    : LastBossShootNormalArrowRoot(arg) {}

LastBossShootGaleArrowRoot::~LastBossShootGaleArrowRoot() = default;

bool LastBossShootGaleArrowRoot::init_(sead::Heap* heap) {
    return LastBossShootNormalArrowRoot::init_(heap);
}

// NON_MATCHING: pure codegen difference. The wrist matrix and the updated transform are computed
// with the same floating-point operations in the same order, but this build spills the wrist
// matrix to the stack and reloads its components instead of keeping them in callee-saved
// registers as the original does, and it stores the arrow's translation before
// setThisActorAsChild instead of keeping it in callee-saved registers across that call.
void LastBossShootGaleArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    LastBossShootNormalArrowRoot::enter_(params);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor());
    if (!enemy)
        return;

    sead::FormatFixedSafeString<32> name("%s%d", mPartsName_s.cstr(), mShotArrowNum);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(enemy->getPartsActorList(), name),
                            &accessor);
    if (!accessor.hasProc())
        return;

    sead::Matrix34f bone_mtx;
    const gsys::BoneAccessKey key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(enemy->getModel()->searchBone("Wrist_ML"));
    if (key.isValid()) {
        enemy->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &bone_mtx, key.bone_index);
    } else {
        bone_mtx = enemy->getMtx();
    }

    sead::Matrix34f mtx = bone_mtx;

    // Spawn the arrow four units in front of the wrist bone, rotated by the configured angle.
    sead::Matrix34f rot;
    rot.makeR(sArrowRotate);
    sead::Vector3f offset(0.0f, 0.0f, 4.0f);
    offset.rotate(bone_mtx);
    offset.rotate(rot);
    mtx.setTranslation(bone_mtx.getTranslation() + offset);

    accessor.setThisActorAsChild(getActor(), false);
    accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
}

void LastBossShootGaleArrowRoot::leave_() {
    LastBossShootNormalArrowRoot::leave_();

    if (mShotArrowNum != 0)
        return;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor())) {
        sead::FormatFixedSafeString<32> name("%s%d", mPartsName_s.cstr(), mShotArrowNum);
        if (ksys::act::getActorPartsActor(enemy->getPartsActorList(), name).hasProcInCalcState()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(
                &ksys::act::getActorPartsActor(enemy->getPartsActorList(), name), &accessor);
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    if (getActor()->getConnectedCalcChild())
        getActor()->resetConnectedCalcChild(false);
}

void LastBossShootGaleArrowRoot::calc_() {
    LastBossShootNormalArrowRoot::calc_();
}

void LastBossShootGaleArrowRoot::loadParams_() {
    LastBossShootNormalArrowRoot::loadParams_();
}

}  // namespace uking::ai
