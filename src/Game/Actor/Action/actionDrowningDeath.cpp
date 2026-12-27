#include "Game/Actor/Action/actionDrowningDeath.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

DrowningDeath::DrowningDeath(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DrowningDeath::~DrowningDeath() = default;

bool DrowningDeath::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DrowningDeath::enter_(ksys::act::ai::InlineParamPack* params) {
    mUseRagdoll = false;
    if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor)) {
        if (actor->mRagdollHelper)
            mUseRagdoll = act::isFullRagdollActive(actor->mRagdollHelper);
    }

    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mLifeGageState = 1;

    if (mUseRagdoll)
        playAS("Die", false, 0, 0, -1.0f);
    else
        playAS("Drown", false, 0, 0, -1.0f);

    if (auto* cc = mActor->getCharacterController())
        mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
    ai::dropAllWeapons(mActor, &sead::Vector3f::zero, true, false, nullptr, false);
}

void DrowningDeath::leave_() {
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void DrowningDeath::loadParams_() {
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
}

void DrowningDeath::calc_() {
    if (mUseRagdoll) {
        if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor)) {
            auto* helper = actor->mRagdollHelper;
            if (auto* cc = actor->getCharacterController()) {
                // The original assumes the helper and the configured bone remain available.
                sead::Matrix34f mtx;
                if (helper)
                    act::getRagdollBoneMtxAlignedToGround(helper, &mtx, mPosBaseRagdollRbName_s);
                if (!ksys::util::isMatrixInvalid(mtx))
                    cc->setMtxForMove(mtx);
            }
        }
    } else if (auto* cc = mActor->getCharacterController()) {
        sead::Vector3f velocity;
        cc->getVelocity(&velocity);
        ksys::VFR::multiply(&velocity.x, 0.65f);
        ksys::VFR::multiply(&velocity.y, 0.1f);
        ksys::VFR::multiply(&velocity.z, 0.65f);
        cc->setVelocity(velocity);
        act::dampCharacterControllerAngularVelocity(cc, 0.85f);
    }

    if (isFinishedAS(0, 0))
        ai::callDeleteAndCreateDropAndEmit(mActor, 0);
}

}  // namespace uking::action
