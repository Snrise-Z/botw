#include "Game/Actor/AI/aiTargetLastDamagedPos.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"

namespace uking::ai {

TargetLastDamagedPos::TargetLastDamagedPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastDamagedPos::~TargetLastDamagedPos() = default;

bool TargetLastDamagedPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastDamagedPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastDamagedPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastDamagedPos::leave_() {
    TargetActorPos::leave_();
}

void TargetLastDamagedPos::loadParams_() {
    TargetActorPos::loadParams_();
}

void TargetLastDamagedPos::getTargetPos(sead::Vector3f* pos) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy) {
        pos->set(0.0f, 0.0f, 0.0f);
        return;
    }

    enemy->mInterestTargetMtx.getTranslation(*pos);
}

}  // namespace uking::ai
