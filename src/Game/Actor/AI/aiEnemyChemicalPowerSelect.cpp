#include "Game/Actor/AI/aiEnemyChemicalPowerSelect.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyChemicalPowerSelect::EnemyChemicalPowerSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyChemicalPowerSelect::~EnemyChemicalPowerSelect() = default;

bool EnemyChemicalPowerSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyChemicalPowerSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (uking::act::isActorChemicalStateActiveForOwnTypeMaybe(mActor, -1))
        changeChild("ケミカル有効", params);
    else
        changeChild("ケミカル無効", params);
}

void EnemyChemicalPowerSelect::calc_() {}

void EnemyChemicalPowerSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool EnemyChemicalPowerSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyChemicalPowerSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

void EnemyChemicalPowerSelect::loadParams_() {}

}  // namespace uking::ai
