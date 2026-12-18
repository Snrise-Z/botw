#include "Game/Actor/AI/aiEternalPlayerTarget.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

EternalPlayerTarget::EternalPlayerTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EternalPlayerTarget::~EternalPlayerTarget() = default;

bool EternalPlayerTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EternalPlayerTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    setTargetAndSelectAliveStateChild(true);
}

void EternalPlayerTarget::setTargetAndSelectAliveStateChild(bool force_change) {
    ksys::act::ActorLinkConstDataAccess access;

    act::PlayerInfo::getPlayerMaybe(&access);
    setEnemyTarget(getActor(), &act::PlayerInfo::getSomeProcLink(), &access.getActorMtx(),
                   ksys::act::acc::getPosition2(access));

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
        enemy->getTargetInfo().mState = 5;

    if (uking::act::isPlayerDead()) {
        if (force_change || !isCurrentChild("プレイヤー死亡"))
            changeChild("プレイヤー死亡");
    } else {
        if (force_change || !isCurrentChild("プレイヤー生存"))
            changeChild("プレイヤー生存");
    }

    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
}

void EternalPlayerTarget::calc_() {
    if (getCurrentChild()->isChangeable())
        setTargetAndSelectAliveStateChild(false);
}

void EternalPlayerTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool EternalPlayerTarget::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool EternalPlayerTarget::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool EternalPlayerTarget::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EternalPlayerTarget::loadParams_() {}

}  // namespace uking::ai
