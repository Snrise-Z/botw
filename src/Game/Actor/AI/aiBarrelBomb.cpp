#include "Game/Actor/AI/aiBarrelBomb.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

BarrelBomb::BarrelBomb(const InitArg& arg) : SimpleLiftable(arg) {}

bool BarrelBomb::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void BarrelBomb::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);

    auto* body = getActor()->getMainBody();
    if (!body)
        return;

    if (!*mIsFixedPlace_m)
        return;

    if (mIsMotionTypeFixed)
        return;

    body->changeMotionType(ksys::phys::MotionType::Fixed);
    mIsMotionTypeFixed = true;
}

void BarrelBomb::calc_() {
    if (isCurrentChild("爆発"))
        return;

    auto* chemical = getActor()->getChemicalStuff();
    if (chemical && chemical->mElementState == ksys::act::ElementState::Ignited) {
        mGrabReceiver.mReceived = false;
        mGrabReceiver.mLink.reset();
        static_cast<uking::act::MessageReceiverLink&>(mGrabReceiver).resetPayload();
        ksys::act::disableAllAttClients(getActor());
        changeChild("爆発");
        return;
    }

    auto* life = getActor()->getLife();
    if (life && *life < 1) {
        if (chemical)
            chemical->ignite();
        else
            getActor()->deleteAndEmit(ksys::act::BaseProc::DeleteReason::Normal);
    }

    SimpleLiftable::calc_();
}

void BarrelBomb::leave_() {
    SimpleLiftable::leave_();
}

void BarrelBomb::loadParams_() {
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

}  // namespace uking::ai
