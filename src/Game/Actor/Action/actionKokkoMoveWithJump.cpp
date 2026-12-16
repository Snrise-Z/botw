#include "Game/Actor/Action/actionKokkoMoveWithJump.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

KokkoMoveWithJump::KokkoMoveWithJump(const InitArg& arg) : KokkoMove(arg) {}

KokkoMoveWithJump::~KokkoMoveWithJump() = default;

bool KokkoMoveWithJump::init_(sead::Heap* heap) {
    return KokkoMove::init_(heap);
}

void KokkoMoveWithJump::enter_(ksys::act::ai::InlineParamPack* params) {
    KokkoMove::enter_(params);

    auto* cc = mActor->getCharacterController();
    if (!cc || !mActor->getNavMeshCharacter()) {
        setFailed();
        return;
    }

    if (!*mIsJump_d || cc->getState() != 0)
        return;

    cc->addImpulse(*mJumpDir_s * (*mJumpSpeed_s * cc->getMass()));
}

void KokkoMoveWithJump::leave_() {
    KokkoMove::leave_();
}

void KokkoMoveWithJump::loadParams_() {
    KokkoMove::loadParams_();
    getStaticParam(&mJumpSpeed_s, "JumpSpeed");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mIsJump_d, "IsJump");
}

void KokkoMoveWithJump::calc_() {
    KokkoMove::calc_();
}

bool KokkoMoveWithJump::isJump() const {
    return *mIsJump_d;
}

}  // namespace uking::action
