#include "Game/Actor/AI/aiDisplaySelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DisplaySelect::DisplaySelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DisplaySelect::~DisplaySelect() = default;

bool DisplaySelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool DisplaySelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool DisplaySelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DisplaySelect::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChildByVisibility(params);
}

void DisplaySelect::changeChildByVisibility(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    bool is_visible;
    if (*mRadius_s <= 0.0f)
        is_visible = cam::isInCameraFrustum(pos);
    else
        is_visible = visibilityCheckMaybe(pos, *mRadius_s);

    if (is_visible) {
        if (!isCurrentChild("画面内"))
            changeChild("画面内", params);
    } else {
        if (!isCurrentChild("画面外"))
            changeChild("画面外", params);
    }
}

void DisplaySelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (!*mIsCheckEveryFrame_s)
        return;

    changeChildByVisibility(nullptr);
}

void DisplaySelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DisplaySelect::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

}  // namespace uking::ai
