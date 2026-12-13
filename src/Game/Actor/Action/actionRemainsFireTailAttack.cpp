#include "Game/Actor/Action/actionRemainsFireTailAttack.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

RemainsFireTailAttack::RemainsFireTailAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RemainsFireTailAttack::~RemainsFireTailAttack() = default;

bool RemainsFireTailAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemainsFireTailAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASKeyName_s.cstr(), *mIsIgnoreSame_s, 0, 0, -1.0f);
}

void RemainsFireTailAttack::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsFireTailAttack::loadParams_() {
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void RemainsFireTailAttack::calc_() {
    ksys::act::Actor* actor = getActor();

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);

    if (auto* cc = actor->getCharacterController()) {
        uking::act::dampCharacterControllerLinearVelocity(cc, 0.0f);
        uking::act::dampCharacterControllerAngularVelocity(cc, 0.0f);
    } else if (auto* body = actor->getMainBody()) {
        uking::act::dampRigidBodyLinearVelocity(body, 0.0f);
        uking::act::dampRigidBodyAngularVelocity(body, 0.0f);
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
