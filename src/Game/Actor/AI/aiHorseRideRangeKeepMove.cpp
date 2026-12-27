#include "Game/Actor/AI/aiHorseRideRangeKeepMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideRangeKeepMove::HorseRideRangeKeepMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRideRangeKeepMove::~HorseRideRangeKeepMove() = default;

bool HorseRideRangeKeepMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseRideRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!hasEnemyTarget(mActor)) {
        setFailed();
        return;
    }
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("指令", &pack);
}

void HorseRideRangeKeepMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideRangeKeepMove::loadParams_() {
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
}

}  // namespace uking::ai
