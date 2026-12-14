#include "Game/Actor/Action/actionFadeoutDelete.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

FadeoutDelete::FadeoutDelete(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FadeoutDelete::~FadeoutDelete() = default;

bool FadeoutDelete::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FadeoutDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(static_cast<f32>(*mFadeoutTime_s));

    if (auto* attention = mActor->getAttention())
        attention->disableAllClients();
}

void FadeoutDelete::leave_() {
    ksys::act::ai::Action::leave_();
}

void FadeoutDelete::loadParams_() {
    getStaticParam(&mFadeoutTime_s, "FadeoutTime");
    getStaticParam(&mDeleteType_s, "DeleteType");
}

// NON_MATCHING: the actor pointer load is hoisted out of the if-else arms and the branch is
// inverted.
void FadeoutDelete::calc_() {
    mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        if (*mDeleteType_s == 1)
            mActor->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                             ksys::act::BaseProc::DeleteReason::Normal, nullptr);
        else
            mActor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                             ksys::act::BaseProc::DeleteReason::Normal, nullptr);
    }
}

}  // namespace uking::action
