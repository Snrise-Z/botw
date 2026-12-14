#include "Game/Actor/AI/aiMagnetglove.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

Magnetglove::Magnetglove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

Magnetglove::~Magnetglove() = default;

bool Magnetglove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void Magnetglove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(
        act::PlayerInfo::getSomeProcLink().getProc(nullptr, mActor));

    if (sead::IsDerivedFrom<uking::act::PlayerBase>(actor) &&
        (static_cast<uking::act::PlayerBase*>(actor)->mPlayerStateFlags & 0x40)) {
        changeChild("マグネフォース発生");
    } else {
        changeChild("所持");
    }
}

void Magnetglove::leave_() {
    mActor->clearModelBindInfo(&mModelBindInfo);
}

void Magnetglove::calc_() {
    if (isCurrentChild("消滅"))
        return;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(
        act::PlayerInfo::getSomeProcLink().getProc(nullptr, mActor));
    if (!sead::IsDerivedFrom<uking::act::PlayerBase>(actor)) {
        setFailed();
        return;
    }

    auto* player = static_cast<uking::act::PlayerBase*>(actor);

    mModelBindInfo.getLink().acquire(actor, false);
    ksys::act::ActorBind& bind = mModelBindInfo;
    bind.resetKey(&bind.getLink());
    mModelBindInfo.mBoneName = "Weapon_R";
    mModelBindInfo.mKey.getKey().reset();
    mActor->setModelBindInfo(&mModelBindInfo);

    if (auto* body = mActor->getMainBody())
        body->setTransform(mActor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("所持") && (player->mPlayerStateFlags & 0x40))
            changeChild("マグネフォース発生");
    } else if (child->isChangeable()) {
        if (isCurrentChild("所持")) {
            if (player->mPlayerStateFlags & 0x40)
                changeChild("マグネフォース発生");
            else {
                mActor->clearModelBindInfo(&mModelBindInfo);
                changeChild("消滅");
            }
        } else if (isCurrentChild("マグネフォース発生")) {
            if (!(player->mPlayerStateFlags & 0x40)) {
                mActor->clearModelBindInfo(&mModelBindInfo);
                changeChild("消滅");
            }
        }
    }
}

void Magnetglove::loadParams_() {}

}  // namespace uking::ai
