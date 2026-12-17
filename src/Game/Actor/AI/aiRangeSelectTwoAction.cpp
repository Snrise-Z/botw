#include "Game/Actor/AI/aiRangeSelectTwoAction.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RangeSelectTwoAction::RangeSelectTwoAction(const InitArg& arg) : RangeSelectAction(arg) {}

RangeSelectTwoAction::~RangeSelectTwoAction() = default;

void RangeSelectTwoAction::loadParams_() {
    RangeSelectAction::loadParams_();
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
}

bool RangeSelectTwoAction::isFarFromTarget() const {
    const f32 reach = getWeaponReachDist();
    const f32 base = *mBaseDist_s;
    const f32 dist = getDistanceToTargetPos();
    return dist > base + *mFarDist_s + reach;
}

void RangeSelectTwoAction::selectActionByDistance() {
    const bool far = isFarFromTarget();
    auto* child = getCurrentChild();

    if (far) {
        if (child && isCurrentChild("遠距離"))
            return;

        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("遠距離", &params);
    } else {
        if (child && isCurrentChild("近距離"))
            return;

        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("近距離", &params);
    }
}

}  // namespace uking::ai
