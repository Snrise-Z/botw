#include "Game/Actor/Action/actionBeeDamaged.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::action {

// NON_MATCHING: The timer rate is cleared before its current and previous values.
BeeDamaged::BeeDamaged(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BeeDamaged::~BeeDamaged() = default;

bool BeeDamaged::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

static void setDamageMovement(act::Swarm* swarm) {
    swarm->mMoveController.moveMode = 0;
    swarm->mMoveController.rotationMode = 2;
}

void BeeDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }
    auto* damage_mgr = sead::DynamicCast<act::DamageManagerBase>(mActor->getDamageMgr());
    if (!damage_mgr) {
        setFailed();
        return;
    }

    sead::Vector3f hit_pos;
    if (!damage_mgr->getPosition(&hit_pos))
        mActor->getMtx().getTranslation(hit_pos);

    const s32 num_units = swarm->mUnits.size();
    for (s32 i = 0; i < num_units; ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;
        auto dir = unit->mLocalMtx.getTranslation() - hit_pos;
        dir.normalize();
        if (dir == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
            dir = sead::Vector3f::ez;
            sead::rotateY(&dir, sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f) *
                                    sead::Mathf::pi());
            sead::rotateZ(&dir, sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f) *
                                    sead::Mathf::pi());
        }
        auto velocity = *mSubActorSpeed_s * dir;
        velocity.y += *mAddYSpeed_s;
        unit->mVelocity.value = velocity;
        unit->mVelocity.prev_value = velocity;
    }
    mHitPos = hit_pos;
    mTimer.reset(*mTime_s);
    act::Swarm::removeTargetBodiesFromWorld(mActor);
    setDamageMovement(swarm);
}

void BeeDamaged::leave_() {
    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor))
        swarm->mMoveController.rotationMode = 0;
    act::Swarm::addTargetBodiesToWorld(mActor);
}

void BeeDamaged::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSubActorSpeed_s, "SubActorSpeed");
    getStaticParam(&mAddYSpeed_s, "AddYSpeed");
}

// NON_MATCHING: The X and Z components of the target and actor positions are loaded
// in a different order and the horizontal direction is stored one component at a time.
void BeeDamaged::calc_() {
    if (*mTime_s > 0) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
    }
    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor))
        setDamageMovement(swarm);

    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    const sead::Vector3f velocity(0.0f, *mAddYSpeed_s * 30.0f, 0.0f);
    controller->setVelocity(velocity);

    const auto& target = ai::hasEnemyTarget(mActor) ? *ai::getEnemyTargetPos(mActor) : mHitPos;
    auto dir = target - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();
    if (dir.x == 0.0f && dir.z == 0.0f) {
        act::dampCharacterControllerAngularVelocity(controller, 0.9f);
    } else {
        act::getActorRotationMatrix(&mRotation, mActor);
        act::rotateMtx33TowardsDirAtSpeed(&mRotation, dir, sead::Vector3f::ey, true,
                                          sead::Mathf::deg2rad(30.0f));
        act::setCharacterControllerRotationMatrix(&mRotation, controller);
    }
}

}  // namespace uking::action
