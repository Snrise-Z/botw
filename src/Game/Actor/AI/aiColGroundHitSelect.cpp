#include "Game/Actor/AI/aiColGroundHitSelect.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

ColGroundHitSelect::ColGroundHitSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ColGroundHitSelect::~ColGroundHitSelect() = default;

bool ColGroundHitSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ColGroundHitSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (uking::act::isBgGroundHit(getActor(), false))
        changeChild("地上", params);
    else
        changeChild("空中", params);
}

void ColGroundHitSelect::calc_() {
    if (!*mIsCheckEachFrame_s)
        return;

    if (!getCurrentChild()->isChangeable())
        return;

    if (uking::act::isBgGroundHit(getActor(), false)) {
        if (isCurrentChild("空中"))
            changeChild("地上");
    } else {
        if (isCurrentChild("地上"))
            changeChild("空中");
    }
}

bool ColGroundHitSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool ColGroundHitSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

void ColGroundHitSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ColGroundHitSelect::loadParams_() {
    getStaticParam(&mIsCheckEachFrame_s, "IsCheckEachFrame");
}

}  // namespace uking::ai
