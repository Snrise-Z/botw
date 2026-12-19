#include "Game/Actor/AI/aiPriestBossStageRotationSelector.h"

#include "Game/Actor/actPriestBossMetaAIUnit.h"

namespace uking::ai {

PriestBossStageRotationSelector::PriestBossStageRotationSelector(const InitArg& arg)
    : PriestBoss(arg) {}

PriestBossStageRotationSelector::~PriestBossStageRotationSelector() = default;

bool PriestBossStageRotationSelector::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

void PriestBossStageRotationSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    const bool is_rotating = unit->mFlags.isOnBit(Flag(Flag::IsBossBattleRoomRotating));
    mIsBossBattleRoomRotating = is_rotating;
    mWasBossBattleRoomRotating = is_rotating;
    if (is_rotating)
        changeChild("回転あり");
    else
        changeChild("回転なし");
}

void PriestBossStageRotationSelector::calc_() {
    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    const bool was_rotating = mIsBossBattleRoomRotating;
    mWasBossBattleRoomRotating = was_rotating;

    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    const bool is_rotating = unit->mFlags.isOnBit(Flag(Flag::IsBossBattleRoomRotating));
    mIsBossBattleRoomRotating = is_rotating;

    if (is_rotating == was_rotating)
        return;

    if (is_rotating)
        changeChild("回転あり");
    else
        changeChild("回転なし");
}

void PriestBossStageRotationSelector::leave_() {
    PriestBoss::leave_();
}

void PriestBossStageRotationSelector::loadParams_() {
    PriestBoss::loadParams_();
}

}  // namespace uking::ai
