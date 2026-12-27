#include "Game/Actor/AI/aiLastAttackerSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastAttackerSelect::LastAttackerSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastAttackerSelect::~LastAttackerSelect() = default;

bool LastAttackerSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastAttackerSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* target = getEnemyTargetLink(mActor);
    if (target && target->hasProc()) {
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy && enemy->mInterestTargetLink == *target) {
            changeToFoundChild();
            return;
        }
    }
    changeToNotFoundChild();
}

void LastAttackerSelect::changeToFoundChild() {
    sead::Vector3f pos;
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetMtx.getTranslation(pos);
    else
        pos = uking::act::getPlayerPosition();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("発見", &pack);
}

void LastAttackerSelect::changeToNotFoundChild() {
    sead::Vector3f pos;
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetMtx.getTranslation(pos);
    else
        pos = uking::act::getPlayerPosition();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("未発見", &pack);
}

void LastAttackerSelect::calc_() {}

void LastAttackerSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LastAttackerSelect::loadParams_() {}

}  // namespace uking::ai
