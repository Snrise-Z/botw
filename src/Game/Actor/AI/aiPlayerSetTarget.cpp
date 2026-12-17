#include "Game/Actor/AI/aiPlayerSetTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

PlayerSetTarget::PlayerSetTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PlayerSetTarget::~PlayerSetTarget() = default;

bool PlayerSetTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerSetTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ActorLinkConstDataAccess access;

    act::PlayerInfo::getPlayerMaybe(&access);
    setEnemyTarget(mActor, &act::PlayerInfo::getSomeProcLink(), &access.getActorMtx(),
                   ksys::act::acc::getPosition2(access));

    changeChild("行動", params);
}

void PlayerSetTarget::calc_() {}

void PlayerSetTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool PlayerSetTarget::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PlayerSetTarget::isFinished() const {
    return getCurrentChild()->isFinished();
}

void PlayerSetTarget::loadParams_() {}

}  // namespace uking::ai
