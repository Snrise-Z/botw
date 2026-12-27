#include "Game/Actor/AI/aiTargetRangeSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

TargetRangeSelect::TargetRangeSelect(const InitArg& arg) : NewRangeSelect(arg) {}

TargetRangeSelect::~TargetRangeSelect() = default;

void TargetRangeSelect::loadParams_() {
    NewRangeSelect::loadParams_();
    getStaticParam(&mIsXZOnly_s, "IsXZOnly");
}

// NON_MATCHING: Clang shares the target lookup and the X difference between both paths.
// The parameter pointer still controls whether the Y difference contributes to the distance.
f32 TargetRangeSelect::getDistance() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    // The original tests for the parameter itself, not its boolean value.
    if (mIsXZOnly_s)
        return sead::Mathf::sqrt(ksys::util::sqXZDistance(pos, *getEnemyTargetPos(mActor)));
    return (pos - *getEnemyTargetPos(mActor)).length();
}

}  // namespace uking::ai
