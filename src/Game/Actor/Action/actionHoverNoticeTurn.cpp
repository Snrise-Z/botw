#include "Game/Actor/Action/actionHoverNoticeTurn.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::action {

HoverNoticeTurn::HoverNoticeTurn(const InitArg& arg) : NoticeTurn(arg) {}

HoverNoticeTurn::~HoverNoticeTurn() = default;

bool HoverNoticeTurn::init_(sead::Heap* heap) {
    return NoticeTurn::init_(heap);
}

void HoverNoticeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    NoticeTurn::enter_(params);
    mChanger.enter(mActor);
}

void HoverNoticeTurn::leave_() {
    mChanger.restoreGravityOrMotionTypeMaybe(mActor);
    NoticeTurn::leave_();
}

void HoverNoticeTurn::loadParams_() {
    NoticeTurn::loadParams_();
}

void HoverNoticeTurn::calc_() {
    NoticeTurn::calc_();
}

void HoverNoticeTurn::updateVelocity() {
    uking::act::dampLinearVelocity(mActor, 0.1f);
}

}  // namespace uking::action
