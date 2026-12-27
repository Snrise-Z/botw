#include "Game/Actor/AI/aiTargetElevationGapSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetElevationGapSelect::TargetElevationGapSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetElevationGapSelect::~TargetElevationGapSelect() = default;

bool TargetElevationGapSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetElevationGapSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto height = mActor->getMtx().getTranslation().y;
    const auto target_height = getEnemyTargetPos(mActor)->y;
    if (height + *mElvGap_s < target_height)
        changeChild("高い", params);
    else
        changeChild("低い", params);
}

void TargetElevationGapSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetElevationGapSelect::loadParams_() {
    getStaticParam(&mElvGap_s, "ElvGap");
}

void TargetElevationGapSelect::calc_() {}

}  // namespace uking::ai
