#include "Game/Actor/AI/aiRangeSelectThreeAction.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RangeSelectThreeAction::RangeSelectThreeAction(const InitArg& arg) : RangeSelectAction(arg) {}

RangeSelectThreeAction::~RangeSelectThreeAction() = default;

void RangeSelectThreeAction::loadParams_() {
    RangeSelectAction::loadParams_();
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
}

void RangeSelectThreeAction::selectActionByDistance() {
    const f32 reach = getWeaponReachDist();
    const f32 base = *mBaseDist_s;
    const f32 dist = getDistanceToTargetPos();

    if (dist < base + *mNearDist_s + reach) {
        if (getCurrentChild() && isCurrentChild("近距離"))
            return;

        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("近距離", &params);
    } else if (dist < base + *mFarDist_s + reach) {
        if (getCurrentChild() && isCurrentChild("中距離"))
            return;

        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("中距離", &params);
    } else {
        if (getCurrentChild() && isCurrentChild("遠距離"))
            return;

        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("遠距離", &params);
    }
}

}  // namespace uking::ai
