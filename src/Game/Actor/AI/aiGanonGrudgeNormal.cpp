#include "Game/Actor/AI/aiGanonGrudgeNormal.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

GanonGrudgeNormal::GanonGrudgeNormal(const InitArg& arg) : EnemyNormal(arg) {}

GanonGrudgeNormal::~GanonGrudgeNormal() = default;

bool GanonGrudgeNormal::init_(sead::Heap* heap) {
    if (!EnemyNormal::init_(heap))
        return false;

    getActor()->getMtx().getTranslation(mTerritoryCenterPos);
    return true;
}

void GanonGrudgeNormal::calc_() {
    if (isCurrentChild("出現"))
        getActor()->getMtx().getTranslation(mTerritoryCenterPos);

    if (!isCurrentChild("消失"))
        EnemyNormal::calc_();
}

void GanonGrudgeNormal::changeToWaitOrGiveUpByHomeDist() {
    if (getActor()->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsAware)) {
        changeChild("消失");
        return;
    }

    EnemyNormal::changeToWaitOrGiveUpByHomeDist();
}

void GanonGrudgeNormal::changeToInitialState() {
    if (getActor()->getRootAi()->getI() == 5) {
        EnemyNormal::changeToInitialState();
        return;
    }

    changeChild("出現");
}

void GanonGrudgeNormal::getTerritoryCenterPos(sead::Vector3f* pos) {
    pos->set(mTerritoryCenterPos);
}

void GanonGrudgeNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void GanonGrudgeNormal::leave_() {
    EnemyNormal::leave_();
}

void GanonGrudgeNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

}  // namespace uking::ai
