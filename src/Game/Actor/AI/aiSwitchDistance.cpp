#include "Game/Actor/AI/aiSwitchDistance.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SwitchDistance::SwitchDistance(const InitArg& arg) : SwitchAI(arg) {}

SwitchDistance::~SwitchDistance() = default;

bool SwitchDistance::init_(sead::Heap* heap) {
    return SwitchAI::init_(heap);
}

void SwitchDistance::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchAI::enter_(params);
}

void SwitchDistance::calc_() {
    SwitchAI::calc_();
}

inline f32 SwitchDistance::getPlayerDistance() const {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto player_pos = pos;
    if (act::hasPlayerProc())
        player_pos = act::getPlayerPosition();
    return (pos - player_pos).length();
}

bool SwitchDistance::isSignalOn() {
    return getPlayerDistance() <= *mOnDis_s;
}

bool SwitchDistance::shouldTurnOn() {
    auto* child = getCurrentChild();
    const bool turning_off = isCurrentChild("オフ");
    const bool interrupt = !*mChangeSeq_s && turning_off;
    const bool ready = isCurrentChild("オフ待機") && child->isChangeable();
    if ((ready || interrupt) && getPlayerDistance() <= *mOnDis_s)
        return true;
    return false;
}

bool SwitchDistance::shouldTurnOff() {
    auto* child = getCurrentChild();
    const bool turning_on = isCurrentChild("オン");
    const bool interrupt = !*mChangeSeq_s && turning_on;
    const bool ready = isCurrentChild("オン待機") && child->isChangeable();
    if ((ready || interrupt) && getPlayerDistance() >= *mOnDis_s + *mOffsetDis_s)
        return true;
    return false;
}

bool SwitchDistance::isTurnOnFinished() {
    auto* child = getCurrentChild();
    return isCurrentChild("オン") && child->isFinished();
}

bool SwitchDistance::isTurnOffFinished() {
    auto* child = getCurrentChild();
    return isCurrentChild("オフ") && child->isFinished();
}

void SwitchDistance::leave_() {
    SwitchAI::leave_();
}

void SwitchDistance::loadParams_() {
    SwitchAI::loadParams_();
    getStaticParam(&mOnDis_s, "OnDis");
    getStaticParam(&mOffsetDis_s, "OffsetDis");
    getStaticParam(&mChangeSeq_s, "ChangeSeq");
}

}  // namespace uking::ai
