#include "Game/Actor/Action/actionDemoEnemyReset.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

DemoEnemyReset::DemoEnemyReset(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoEnemyReset::~DemoEnemyReset() = default;

bool DemoEnemyReset::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the element state getter is called without setting up its state argument in the
// original (its implementations ignore the argument), so the compiler does not emit the register
// clear that our build emits for the explicit 0; everything else is identical.
void DemoEnemyReset::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor->getASList()->hasAS("Noise_Demo"))
        playAS("Noise_Demo", true, 0, 0, -1.0f);
    else
        playAS("Wait", false, 0, 0, -1.0f);

    if (auto* actor = sead::DynamicCast<uking::act::DynamicActor>(mActor)) {
        if (auto* helper = actor->mRagdollHelper) {
            if (uking::act::isFullRagdollActive(helper))
                uking::act::endRagdoll(helper);
        }

        if (auto* status = static_cast<uking::act::DamageStatus*>(actor->getElementState(0))) {
            for (s32 i = 0; i < 12; ++i)
                status->endStatus(i);
        }

        sead::Matrix34f home_mtx;
        actor->getHomeMtx(&home_mtx);
        if (auto* physics = actor->getPhysics())
            physics->setMtxAndScale(home_mtx, false, false, mActor->getScale().x);

        // These two helpers only touch Actor members, so they can be called on any actor.
        auto* weapon = static_cast<ksys::act::WeaponBase*>(static_cast<ksys::act::Actor*>(actor));
        weapon->setAngularVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
        weapon->setVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
    }

    mWaitOneFrame = true;
}

void DemoEnemyReset::leave_() {
    ksys::act::ai::Action::leave_();
}

void DemoEnemyReset::loadParams_() {}

void DemoEnemyReset::calc_() {
    if (mWaitOneFrame) {
        mWaitOneFrame = false;
        return;
    }

    setFinished();
}

}  // namespace uking::action
