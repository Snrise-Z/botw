#include "Game/Actor/Action/actionDeleteInGround.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::action {

DeleteInGround::DeleteInGround(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DeleteInGround::~DeleteInGround() = default;

bool DeleteInGround::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only. The loads of the AS name pointer, of the empty string constant and
// of the actor pointer are scheduled in a different order; the instructions are otherwise
// identical.
void DeleteInGround::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::clearActorStasisFlags10And4(mActor);

    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 1;

    uking::act::setTgtBodyContactLayerSensorQueryOnly(mActor);

    auto* actor = mActor;
    if (mASName_s.isEmpty()) {
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFinished();
    } else if (auto* rideable = actor->getRideableUnchecked()) {
        uking::act::playASByName(&rideable->mASController, mASName_s);
    } else {
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    }

    if (auto* cc = mActor->getCharacterController())
        uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey, 0.0f);

    uking::act::disableAttClientsAndTgtBodyContact(mActor);

    if (auto* source_holder = mActor->getAwarenessSourceHolder())
        source_holder->mIsFrozen = true;
}

void DeleteInGround::leave_() {
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 0;

    if (auto* source_holder = mActor->getAwarenessSourceHolder())
        source_holder->mIsFrozen = false;

    uking::act::restoreTgtBodyContactLayer(mActor);
    mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

void DeleteInGround::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: codegen only. The store of the scaled gravity's z component is scheduled after the
// setup of the call arguments instead of before it; the values computed and stored are identical.
void DeleteInGround::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* actor = mActor;
    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);
    gravity = gravity * (1.0f / 900.0f);
    uking::act::dampHorizontalLinearVelocity(actor, gravity, 0.0f);
    uking::act::reduceAngularVelocityByRatio(actor, 0.0f);

    if (isFinishedAS(0, 0)) {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFinished();
    }
}

}  // namespace uking::action
