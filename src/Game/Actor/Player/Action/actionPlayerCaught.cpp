#include "Game/Actor/Player/Action/actionPlayerCaught.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

PlayerCaught::PlayerCaught(const InitArg& arg) : PlayerAction(arg) {}

PlayerCaught::~PlayerCaught() = default;

// NON_MATCHING: register allocation only. The original keeps the player pointer in a callee-saved
// register across the model bind setup and reloads it afterwards, while this version reloads it
// before fetching the carried bone name and the carried transform (one extra load). Every call,
// condition and stored value is identical.
void PlayerCaught::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x4000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);

    mBind.getLink().acquire(sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent()),
                            false);
    ksys::act::ActorBind& bind = mBind;
    bind.resetKey(&bind.getLink());

    mBind.mLinkedBoneName = uking::ai::getCarriedBoneName(mActor)->cstr();
    mBind.mBoneName = "Skl_Root";
    mBind.mLinkedBoneKey.reset();
    mBind.mBoneKey.reset();
    mBind.mOffsetMtx = *uking::ai::getCarriedMtx(mActor);

    mActor->setModelBindInfo(&mBind);
    mActor->setLinearAndAngularVelocity(sead::Vector3f::zero, sead::Vector3f::zero);
    if (auto* physics = mActor->getPhysics())
        physics->restoreRigidBodySetSystemGroupHandlers();
}

void PlayerCaught::calc_() {
    auto* actor = mActor;

    if (actor->getConnectedCalcParent()) {
        auto* parent = sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcParent());
        if (parent && parent->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget))
            actor->resetConnectedCalcParent(false);
    } else {
        setFinished();
    }

    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f contact_pos;
    if (!cc->getRigidBody()->getContactPoint(&contact_pos, nullptr, nullptr, nullptr, nullptr,
                                             nullptr))
        return;

    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    sead::Vector3f pos;
    cc->getCurrentRigidBodyPosition(&pos);
    if ((actor_pos - pos).length() > 3.0f) {
        mActor->resetConnectedCalcParent(false);
        setFailed();
    }
}

void PlayerCaught::leave_() {
    mActor->resetConnectedCalcParent(false);
    mActor->clearModelBindInfo(&mBind);
    if (auto* physics = mActor->getPhysics())
        physics->setSystemGroupHandlerForRigidBodySets();
    static_cast<uking::act::Player*>(mActor)->rotateUpToDirection({0.0f, 1.0f, 0.0f}, 2.0f);
}

bool PlayerCaught::isChangeable() const {
    return false;
}

}  // namespace uking::action
