#include "Game/Actor/AI/aiEnemyTired.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyTired::EnemyTired(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyTired::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    changeChild("見まわす");
}

void EnemyTired::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("帰還")) {
            if (isFailed())
                setFailed();
            else
                setFinished();
        } else {
            changeToReturnChild();
        }
    }
}

void EnemyTired::changeToReturnChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    pack.addVec3(home_pos, "TargetPos", -1);
    changeChild("帰還", &pack);
}

void EnemyTired::loadParams_() {}

}  // namespace uking::ai
