#include "Game/Actor/AI/aiDangerAvoidFlagSelect.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

DangerAvoidFlagSelect::DangerAvoidFlagSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DangerAvoidFlagSelect::~DangerAvoidFlagSelect() = default;

void DangerAvoidFlagSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const auto* enemy_level = enemy->getParam()->getRes().mGParamList->getEnemyLevel();
        if (enemy_level && enemy_level->mIsAvoidDanger.ref()) {
            changeChild("避ける", params);
            return;
        }
    }

    changeChild("通常", params);
}

void DangerAvoidFlagSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    }
}

bool DangerAvoidFlagSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    return getCurrentChild()->isFinished();
}

void DangerAvoidFlagSelect::loadParams_() {}

}  // namespace uking::ai
