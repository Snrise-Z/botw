#include "Game/Actor/AI/aiTargetActorDistanceSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetActorDistanceSelect::TargetActorDistanceSelect(const InitArg& arg)
    : TargetDistanceSelect(arg) {}

TargetActorDistanceSelect::~TargetActorDistanceSelect() = default;

bool TargetActorDistanceSelect::init_(sead::Heap* heap) {
    return TargetDistanceSelect::init_(heap);
}

void TargetActorDistanceSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetDistanceSelect::enter_(params);
}

void TargetActorDistanceSelect::calc_() {
    if (!getEnemyTargetLinkOrEmpty(mActor)->hasProc())
        setFailed();

    TargetDistanceSelect::calc_();
}

void TargetActorDistanceSelect::leave_() {
    TargetDistanceSelect::leave_();
}

void TargetActorDistanceSelect::loadParams_() {
    TargetDistanceSelect::loadParams_();
}

f32 TargetActorDistanceSelect::getTargetDistanceSq() const {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(getEnemyTargetLinkOrEmpty(mActor), &accessor)) {
        const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
        return (mActor->getMtx().getTranslation() - target_pos).squaredLength();
    }

    return TargetDistanceSelect::getTargetDistanceSq();
}

}  // namespace uking::ai
