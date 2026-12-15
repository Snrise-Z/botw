#include "Game/Actor/AI/aiEnemyVacuumBombSelect.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

EnemyVacuumBombSelect::EnemyVacuumBombSelect(const InitArg& arg) : EnemyVacuumBombSelectBase(arg) {}

EnemyVacuumBombSelect::~EnemyVacuumBombSelect() = default;

bool EnemyVacuumBombSelect::init_(sead::Heap* heap) {
    return EnemyVacuumBombSelectBase::init_(heap);
}

void EnemyVacuumBombSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyVacuumBombSelectBase::enter_(params);
}

void EnemyVacuumBombSelect::calc_() {
    EnemyVacuumBombSelectBase::calc_();
}

void EnemyVacuumBombSelect::leave_() {
    EnemyVacuumBombSelectBase::leave_();
}

void EnemyVacuumBombSelect::loadParams_() {
    EnemyVacuumBombSelectBase::loadParams_();
}

bool EnemyVacuumBombSelect::isVacuumTarget(ksys::act::BaseProcLink* link) {
    return uking::act::isExplosivesEnemyAILink(link);
}

}  // namespace uking::ai
