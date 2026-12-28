#include "Game/Actor/AI/aiChildSelector.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ChildSelector::ChildSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChildSelector::~ChildSelector() = default;

bool ChildSelector::isFailed() const {
    if (isFinished())
        return false;
    if (getCurrentChild()->isFailed())
        return true;
    return *mIsNoChildForceEnd_s && !mActor->getConnectedCalcChild();
}

bool ChildSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool ChildSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChildSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* target = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (isFavoriteTarget(target))
        changeChild("成立", params);
    else
        changeChild("非成立", params);
}

void ChildSelector::calc_() {
    if (!*mIsCheckEveryFrame_s || !getCurrentChild()->isChangeable())
        return;

    auto* target = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (isFavoriteTarget(target)) {
        if (!isCurrentChild("成立"))
            changeChild("成立");
    } else {
        if (!isCurrentChild("非成立"))
            changeChild("非成立");
    }
}

// ChildFavoriteSelector supplies the food preference test. The base never accepts a target.
bool ChildSelector::isFavoriteTarget(ksys::act::BaseProc* target) {
    return false;
}

void ChildSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChildSelector::loadParams_() {
    getStaticParam(&mIsNoChildForceEnd_s, "IsNoChildForceEnd");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

}  // namespace uking::ai
