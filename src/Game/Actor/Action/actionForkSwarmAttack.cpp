#include "Game/Actor/Action/actionForkSwarmAttack.h"

#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

ForkSwarmAttack::ForkSwarmAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkSwarmAttack::~ForkSwarmAttack() = default;

bool ForkSwarmAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkSwarmAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* actor = mActor;
    if (!sead::IsDerivedFrom<uking::act::Enemy>(actor)) {
        setFailed();
        return;
    }

    mIsAttackRigidBodyRemoved = false;
    uking::act::addAllAttackRigidBodiesToWorld(actor);

    auto* sensor = uking::act::getActorAttackSensor(actor);

    u32 attack_attr = 0;
    switch (*mAttackIntensity_s) {
    case 0:
        attack_attr = 0;
        break;
    case 1:
        attack_attr = 1;
        break;
    case 2:
        attack_attr = 2;
        break;
    case 3:
        attack_attr = 4;
        break;
    default:
        attack_attr = 0;
        break;
    }

    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x2000, attack_attr, attack->mPower.ref(), attack->mImpulse.ref(),
                            0, 1, -1, false, 1, -1);
}

void ForkSwarmAttack::leave_() {
    auto* actor = mActor;
    if (sead::IsDerivedFrom<uking::act::Enemy>(actor))
        uking::act::removeAllAttackRigidBodiesFromWorld(actor);
}

void ForkSwarmAttack::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsAttackOnce_s, "IsAttackOnce");
}

void ForkSwarmAttack::calc_() {
    if (!*mIsAttackOnce_s || mIsAttackRigidBodyRemoved)
        return;

    const s32 num_infos = uking::act::getNumAttackInfo(mActor);
    for (s32 i = 0; i < num_infos; ++i) {
        auto* info = uking::act::getAttackInfo(mActor, i);
        if (!ksys::act::isPlayerProfile(&info->mProcLink))
            continue;

        auto* actor = mActor;
        if (sead::IsDerivedFrom<uking::act::Enemy>(actor)) {
            uking::act::removeAllAttackRigidBodiesFromWorld(actor);
            mIsAttackRigidBodyRemoved = true;
            break;
        }
    }
}

}  // namespace uking::action
