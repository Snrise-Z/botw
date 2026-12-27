#include "Game/Actor/Action/actionPlayASForDemo.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PlayASForDemo::PlayASForDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PlayASForDemo::~PlayASForDemo() = default;

bool PlayASForDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PlayASForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void PlayASForDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void PlayASForDemo::loadParams_() {
    getStaticParam(&mAnimeDrivenSettings_s, "AnimeDrivenSettings");
    getDynamicParam(&mTargetIndex_d, "TargetIndex");
    getDynamicParam(&mSeqBank_d, "SeqBank");
    getDynamicParam(&mIsEnabledAnimeDriven_d, "IsEnabledAnimeDriven");
    getDynamicParam(&mClothWarpMode_d, "ClothWarpMode");
    getDynamicParam(&mMorphingFrame_d, "MorphingFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayASForDemo::calc_() {
    ksys::act::ai::Action::calc_();
}

f32 PlayASForDemo::getSyncFrame() const {
    if (auto* list = mActor->getASList())
        return list->getSequenceValue(0, 0, &ksys::as::getSlotFrame, 0);
    return 0.0f;
}

bool PlayASForDemo::shouldSyncFrame() const {
    return false;
}

f32 PlayASForDemo::getMorphingFrame() const {
    if (*mTargetIndex_d == -1 && *mMorphingFrame_d >= 0.0f)
        return *mMorphingFrame_d;
    return -1.0f;
}

}  // namespace uking::action
