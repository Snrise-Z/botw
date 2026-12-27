#include "Game/Actor/AI/aiOnRagdollSelect.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRagdollHelper.h"

namespace uking::ai {

OnRagdollSelect::OnRagdollSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OnRagdollSelect::~OnRagdollSelect() = default;

bool OnRagdollSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OnRagdollSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto* actor = sead::DynamicCast<act::DynamicActor>(mActor);
    bool active;
    if (actor && actor->mRagdollHelper)
        active = act::isFullRagdollActive(actor->mRagdollHelper);
    else
        active = act::isRagdollAddedToWorld(mActor);

    if (active)
        changeChild("ラグドール中", params);
    else
        changeChild("通常", params);
}

void OnRagdollSelect::calc_() {}

void OnRagdollSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void OnRagdollSelect::loadParams_() {}

}  // namespace uking::ai
