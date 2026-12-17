#include "Game/Actor/Action/actionRemainsWaterChaseBulletFall.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

RemainsWaterChaseBulletFall::RemainsWaterChaseBulletFall(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainsWaterChaseBulletFall::~RemainsWaterChaseBulletFall() = default;

bool RemainsWaterChaseBulletFall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemainsWaterChaseBulletFall::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mEndTimer_s);

    auto* body = mActor->getMainBody();
    if (body) {
        mPrevIgnoreWater = body->hasFlag(ksys::phys::RigidBody::Flag::IgnoreWater);
        body->setIgnoreWater(true);
        body->setLinearVelocity(getFallSpeedByDamageState());
    }

    if (auto* as_list = mActor->getASList())
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
}

void RemainsWaterChaseBulletFall::leave_() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    body->setIgnoreWater(mPrevIgnoreWater);
}

void RemainsWaterChaseBulletFall::loadParams_() {
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mSetVelocity_s, "SetVelocity");
    getStaticParam(&mSetVelocityFromWeapon_s, "SetVelocityFromWeapon");
}

void RemainsWaterChaseBulletFall::calc_() {
    if (mTimer.value <= sead::Mathf::epsilon())
        return;

    mTimer.update();
}

sead::Vector3f RemainsWaterChaseBulletFall::getFallSpeedByDamageState() {
    sead::Vector3f velocity = *mSetVelocity_s * sead::Vector3f::ey;

    if (auto* dmg = uking::act::getDamageMgrDerived(mActor)) {
        dmg->getDamageType();
        dmg->getReactionType();
        if (dmg->getReactionType() == 0 || dmg->getReactionType() == 2 ||
            dmg->getReactionType() == 1)
            velocity = *mSetVelocityFromWeapon_s * sead::Vector3f::ey;
    }

    return velocity * 30.0f;
}

// NON_MATCHING: the compiler folds the `0.0f >= in_water_depth` comparison into fcmp against the
// zero immediate, while the original keeps the zero in a register; the branches are equivalent.
bool RemainsWaterChaseBulletFall::isFinished() const {
    auto* actor = mActor;
    if (uking::act::isBgGroundHit(actor, false))
        return true;

    const f32 in_water_depth = *mInWaterDepth_s;
    if (in_water_depth >= 0.0f) {
        if (actor->getInWater()) {
            const f32 actor_y = actor->getMtx().getTranslation().y;
            const f32 water_surface_y = actor->getWaterSurfaceY();
            if (water_surface_y - actor_y >= in_water_depth)
                return true;
        } else if (0.0f >= in_water_depth) {
            return true;
        }
    }

    if (*mEndTimer_s > 0.0f && mTimer.value <= sead::Mathf::epsilon())
        return true;

    return false;
}

}  // namespace uking::action
