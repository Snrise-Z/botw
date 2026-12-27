#include "Game/Actor/AI/aiHorseRideEnemyNormal.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

HorseRideEnemyNormal::HorseRideEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

HorseRideEnemyNormal::~HorseRideEnemyNormal() = default;

bool HorseRideEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void HorseRideEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void HorseRideEnemyNormal::calc_() {
    EnemyNormal::calc_();
    if (isCurrentChild("プレイヤー発見")) {
        const auto* pos = getEnemyTargetPos(mActor);
        getCurrentChild()->setDynamicParam(*pos, "TargetPos");
    }
}

void HorseRideEnemyNormal::resetAwarenessRange() {
    if (auto* awareness = mActor->getAwareness()) {
        awareness->setSensorScale(1.0f);
        awareness->setSensorScale(0, *mSightAwarenessScale_s);
    }
}

void HorseRideEnemyNormal::enlargeAwarenessRange() {
    if (auto* awareness = mActor->getAwareness()) {
        awareness->setSensorScale(*mEnlargeAwnRatio_s);
        awareness->setSensorScale(0,
                                  sead::Mathf::max(*mEnlargeAwnRatio_s, *mSightAwarenessScale_s));
    }
}

void HorseRideEnemyNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (getNoticeType(notice_type) == 6)
        out.state = -1;
    else
        EnemyNormal::getNoticeResponse(out, notice_type);
}

void HorseRideEnemyNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (getNoticeType(notice_type) == 6)
        out.state = -1;
    else
        EnemyNormal::getNoticeResponseOnChildEnd(out, notice_type);
}

void HorseRideEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void HorseRideEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mSightAwarenessScale_s, "SightAwarenessScale");
}

}  // namespace uking::ai
