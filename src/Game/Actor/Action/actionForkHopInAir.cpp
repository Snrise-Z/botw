#include "Game/Actor/Action/actionForkHopInAir.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

ForkHopInAir::ForkHopInAir(const InitArg& arg) : Fork(arg) {}

ForkHopInAir::~ForkHopInAir() = default;

bool ForkHopInAir::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkHopInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    if (auto* cc = mActor->getCharacterController()) {
        cc->setJumping(true);
        cc->setJumpHeight(*mHopHeight_s);
    }
}

void ForkHopInAir::leave_() {
    Fork::leave_();
}

void ForkHopInAir::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mHopHeight_s, "HopHeight");
}

void ForkHopInAir::calc_() {
    Fork::calc_();
}

inline bool ForkHopInAir::isLanding() const {
    return act::isBgGroundHit(mActor, false) || ai::willHitGroundThisFrame(mActor);
}

bool ForkHopInAir::isFinished() const {
    return Fork::isFinished() || (*mEndState_s == 0 && isLanding());
}

bool ForkHopInAir::isFailed() const {
    return Fork::isFailed() || (*mEndState_s == 1 && isLanding());
}

bool ForkHopInAir::isChangeable() const {
    return Fork::isChangeable() || (*mEndState_s == 2 && isLanding());
}

}  // namespace uking::action
