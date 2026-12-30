#include "Game/Actor/AI/aiAssassinMiddleRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

AssassinMiddleRoot::~AssassinMiddleRoot() = default;

bool AssassinMiddleRoot::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void AssassinMiddleRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void AssassinMiddleRoot::leave_() {
    EnemyRoot::leave_();
}

void AssassinMiddleRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mPodModelUnitIdx_s, "PodModelUnitIdx");
    getStaticParam(&mPodNodeName_s, "PodNodeName");
    getStaticParam(&mSheathOffset_s, "SheathOffset");
    getStaticParam(&mMagicUsePartsName_s, "MagicUsePartsName");
}

void AssassinMiddleRoot::updateSilentKillAttClients() {
    using ActorFlag2 = ksys::act::Actor::ActorFlag2;

    auto* actor = mActor;
    if (isCurrentChild("騎乗") || isCurrentChild("リアクション")) {
        ksys::act::disableAttClient(actor, "SleepSilentKill");
        ksys::act::disableAttClient(actor, "AwakeSilentKill");
        return;
    }

    const auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    if (enemy->mInterestTargetFlags.isOnBit(8)) {
        ksys::act::enableAttClient(actor, "SleepSilentKill");
        ksys::act::disableAttClient(actor, "AwakeSilentKill");
        return;
    }

    ksys::act::disableAttClient(actor, "SleepSilentKill");
    const auto* target = getEnemyTargetLinkOrEmpty(actor);
    if (*mForceSealSilentKillCount_a > 0 || actor->getActorFlags2().isOn(ActorFlag2::IsAlert) ||
        (actor->getActorFlags2().isOn(ActorFlag2::IsAware) &&
         *target == uking::act::PlayerInfo::getSomeProcLink())) {
        ksys::act::disableAttClient(actor, "AwakeSilentKill");
    } else {
        ksys::act::enableAttClient(actor, "AwakeSilentKill");
    }
}

}  // namespace uking::ai
