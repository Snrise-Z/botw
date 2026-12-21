#include "Game/Actor/AI/aiTargetPickedItem.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPickedItem::TargetPickedItem(const InitArg& arg) : CommonPickedItem(arg) {}

TargetPickedItem::~TargetPickedItem() = default;

bool TargetPickedItem::isChangeable() const {
    return Ai::isChangeable() && !mAttentionBinder.mReceived;
}

bool TargetPickedItem::init_(sead::Heap* heap) {
    return CommonPickedItem::init_(heap);
}

void TargetPickedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    CommonPickedItem::enter_(params);
}

void TargetPickedItem::calc_() {
    CommonPickedItem::calc_();
    if (isCurrentChild("通常"))
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void TargetPickedItem::changeToNormalChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("通常", &pack);
}

void TargetPickedItem::leave_() {
    CommonPickedItem::leave_();
}

void TargetPickedItem::loadParams_() {
    CommonPickedItem::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
