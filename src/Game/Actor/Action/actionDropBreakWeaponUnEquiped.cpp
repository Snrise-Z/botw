#include "Game/Actor/Action/actionDropBreakWeaponUnEquiped.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

DropBreakWeaponUnEquiped::DropBreakWeaponUnEquiped(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DropBreakWeaponUnEquiped::~DropBreakWeaponUnEquiped() = default;

bool DropBreakWeaponUnEquiped::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DropBreakWeaponUnEquiped::enter_(ksys::act::ai::InlineParamPack*) {
    if (auto* body = mActor->getMainBody())
        body->setLinearVelocity(body->getLinearVelocity() * -0.5f);

    mRemainingKillTime = *mKillTimer_s;
    mBouncesLeft = u32(*mBoundNum_s);
}

void DropBreakWeaponUnEquiped::leave_() {
    ksys::act::ai::Action::leave_();
}

void DropBreakWeaponUnEquiped::loadParams_() {
    getStaticParam(&mBoundNum_s, "BoundNum");
    getStaticParam(&mKillTimer_s, "KillTimer");
}

void DropBreakWeaponUnEquiped::calc_() {
    auto* actor = mActor;
    if (act::hasSteepContact(actor, false) || act::isBgGroundHit(actor, false)) {
        // BoundNum is signed, but the decrement must also wrap for INT_MIN.
        if (s32(mBouncesLeft--) <= 1) {
            actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            setFinished();
        }
    }

    ksys::Timer::update(&mRemainingKillTime, -1.0f);
    if (mRemainingKillTime <= 0.0f) {
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFinished();
    }
}

}  // namespace uking::action
