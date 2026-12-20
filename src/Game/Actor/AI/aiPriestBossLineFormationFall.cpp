#include "Game/Actor/AI/aiPriestBossLineFormationFall.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PriestBossLineFormationFall::PriestBossLineFormationFall(const InitArg& arg)
    : PriestBossFormation(arg) {}

PriestBossLineFormationFall::~PriestBossLineFormationFall() = default;

bool PriestBossLineFormationFall::init_(sead::Heap* heap) {
    return PriestBossFormation::init_(heap);
}

void PriestBossLineFormationFall::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossFormation::enter_(params);
    changeToWait();
    mFallOffsetSet = false;
}

// NON_MATCHING: codegen only. Independent instructions are scheduled differently: the original
// loads the warp height pointer before adding the first component of the fall offset and
// interleaves building the "AppearPosition" parameter name with the height and depth additions,
// and it keeps the scaled sine in a different floating-point register. The calls, the random
// values, the trigonometry and the positions stored on the child are identical.
void PriestBossLineFormationFall::calc_() {
    PriestBossFormation::calc_();

    if (!isCurrentChild("攻撃"))
        return;

    // While the player is taking damage or is dead, the clones drop in around the target from a
    // random position on a ring. Each unit gets its own direction, so the clones stay apart.
    if (uking::act::isPlayerDamageOrDeathActionActiveMaybe() || uking::act::isPlayerDead()) {
        const s32 index = getMetaAIUnit()->findEntryIndexByActor(getActor());
        const f32 angle = static_cast<f32>(index) * (sead::Mathf::pi2() / 9.0f);
        const f32 distance = 3.0f + sead::GlobalRandom::instance()->getF32Range(0.0f, 3.0f);
        mFallOffset = sead::Vector3f(sead::Mathf::cos(angle) * distance, 0.0f,
                                     sead::Mathf::sin(angle) * distance);
    }

    auto* child = getCurrentChild();
    const sead::Vector3f target_pos = getTargetPosAtMetaUnitActorHeight();

    sead::Vector3f appear_pos;
    appear_pos.x = target_pos.x + mFallOffset.x;
    appear_pos.y = target_pos.y + *mWarpHightOffset_s + mFallOffset.y;
    appear_pos.z = target_pos.z + mFallOffset.z;

    child->setDynamicParam(appear_pos, "AppearPosition");
    child->setDynamicParam(target_pos, "TargetPos");
}

// NON_MATCHING: codegen only. The original keeps the target position's height in a
// general-purpose register and loads the three components of the target position separately;
// ours loads the first two components as a pair and keeps the height in a floating-point
// register. The calls, the conditions and the returned position are identical.
sead::Vector3f PriestBossLineFormationFall::getTargetPosAtMetaUnitActorHeight() {
    sead::Vector3f pos = *uking::ai::getEnemyTargetPos(getActor());

    if (getMetaAIUnit()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (getMetaAIUnit()->acquireActor(&accessor))
            pos.y = accessor.getActorMtx().getTranslation().y;
    }

    return pos;
}

// NON_MATCHING: codegen only. The original clears the fall offset with one eight-byte and one
// four-byte store, ours with three four-byte stores, and the setup of the argument registers for
// the second parameter pack entry is scheduled slightly differently. The parameter pack
// contents, the values and the order of the calls are identical.
void PriestBossLineFormationFall::changeToAttack() {
    ksys::act::ai::InlineParamPack pack;
    const sead::Vector3f target_pos = getTargetPosAtMetaUnitActorHeight();
    mFallOffset = sead::Vector3f::zero;
    pack.addVec3(target_pos, "TargetPos", -1);

    sead::Vector3f appear_pos;
    appear_pos.x = target_pos.x;
    appear_pos.y = target_pos.y + *mWarpHightOffset_s;
    appear_pos.z = target_pos.z;
    pack.addVec3(appear_pos, "AppearPosition", -1);

    changeChild("攻撃", &pack);
}

void PriestBossLineFormationFall::changeToPreAttack() {
    // Play the unit's limp animation while the clones prepare their attack.
    sead::FixedSafeString<16> unit_name;
    unit_name.format("%d", getUnitNumber());
    mActor->getASList()->goLimpFromHeadShotMaybe(0x2f, unit_name, 0);
    changeChild("攻撃前", nullptr);
}

void PriestBossLineFormationFall::changeToWait() {
    if (!isCurrentChild("攻撃"))
        changeChild("待機", nullptr);
}

void PriestBossLineFormationFall::updateFormationPhase(uking::act::PriestBossMetaAIUnit* unit) {
    if (!unit)
        return;

    // The original looks the entry index up here even though the result is unused.
    unit->findEntryIndexByActor(getActor());
    PriestBossFormation::updateFormationPhase(unit);
}

void PriestBossLineFormationFall::leave_() {
    PriestBossFormation::leave_();
}

void PriestBossLineFormationFall::loadParams_() {
    PriestBossFormation::loadParams_();
    getStaticParam(&mWarpHightOffset_s, "WarpHightOffset");
}

}  // namespace uking::ai
