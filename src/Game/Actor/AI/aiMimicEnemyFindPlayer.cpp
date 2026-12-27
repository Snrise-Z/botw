#include "Game/Actor/AI/aiMimicEnemyFindPlayer.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

MimicEnemyFindPlayer::MimicEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

MimicEnemyFindPlayer::~MimicEnemyFindPlayer() = default;

void MimicEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    resetLostTimer();
    changeToNotice();
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
}

void MimicEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
    clearBoneControlLookAt(mActor);
}

bool MimicEnemyFindPlayer::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return isCurrentChild("戦闘") && getCurrentChild()->isFinished();
}

void MimicEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mPlayerForceFindDist_s, "PlayerForceFindDist");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

}  // namespace uking::ai
