#include "Game/Actor/AI/behaviorGuardToTargetBarrier.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::behavior {

GuardToTargetBarrier::GuardToTargetBarrier(const InitArg& arg) : GuardFrontBarrier(arg) {}

GuardToTargetBarrier::~GuardToTargetBarrier() = default;

bool GuardToTargetBarrier::init_(sead::Heap* heap) {
    return GuardFrontBarrier::init_(heap);
}

void GuardToTargetBarrier::enter() {
    GuardFrontBarrier::enter();
}

void GuardToTargetBarrier::calc() {
    GuardFrontBarrier::calc();
}

void GuardToTargetBarrier::leave() {
    GuardFrontBarrier::leave();
}

void GuardToTargetBarrier::loadParams() {
    GuardFrontBarrier::loadParams();
}

// NON_MATCHING: the original also clears an unused trailing argument for makeMtxFromForwardAndUp.
void GuardToTargetBarrier::calcBarrierMtx(sead::Matrix34f* mtx) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto forward = *uking::ai::getEnemyTargetPos(mActor);
    forward -= pos;
    forward.y = 0.0f;
    forward.normalize();
    ksys::util::makeMtxFromForwardAndUp(mtx, forward, sead::Vector3f::ey, pos);
}

}  // namespace uking::behavior
