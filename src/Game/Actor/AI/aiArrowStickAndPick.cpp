#include "Game/Actor/AI/aiArrowStickAndPick.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ArrowStickAndPick::ArrowStickAndPick(const InitArg& arg) : CommonPickedItem(arg) {}

ArrowStickAndPick::~ArrowStickAndPick() {
    ;
}

void ArrowStickAndPick::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsNoticeDoUpdated = false;
    CommonPickedItem::enter_(params);
}

void ArrowStickAndPick::loadParams_() {
    CommonPickedItem::loadParams_();
    getDynamicParam(&mStickPos_d, "StickPos");
    getDynamicParam(&mStickPosDiv_d, "StickPosDiv");
    getDynamicParam(&mStickActor_d, "StickActor");
    getDynamicParam(&mStickBodyName_d, "StickBodyName");
}

void ArrowStickAndPick::updateNoticeDoAttClient() {
    if (mIsNoticeDoUpdated)
        return;

    mIsNoticeDoUpdated = true;
    CommonPickedItem::updateNoticeDoAttClient();
}

// NON_MATCHING: instruction scheduling; the string key of the last parameter is materialised after
// the body name lookup instead of before it.
void ArrowStickAndPick::changeToNormalChild() {
    resetPickedItemLink();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mStickPos_d, "StickPos", -1);
    pack.addVec3(*mStickPosDiv_d, "StickPosDiv", -1);
    pack.addActor(*mStickActor_d, "StickActor", -1);
    pack.addPointer(const_cast<char*>(mStickBodyName_d.cstr()), "StickBodyName",
                    ksys::AIDefParamType::String, -1);
    changeChild("通常", &pack);
}

}  // namespace uking::ai
