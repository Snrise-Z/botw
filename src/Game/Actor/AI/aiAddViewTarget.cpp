#include "Game/Actor/AI/aiAddViewTarget.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

AddViewTarget::AddViewTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AddViewTarget::~AddViewTarget() = default;

bool AddViewTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AddViewTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("行動", params);
}

void AddViewTarget::calc_() {
    sead::Vector3f pos;
    getViewTargetPos(&pos);
    setBoneControlLookAtPos(getActor(), pos);
}

void AddViewTarget::leave_() {
    clearBoneControlLookAt(getActor());
}

bool AddViewTarget::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AddViewTarget::isFinished() const {
    return getCurrentChild()->isFinished();
}

void AddViewTarget::loadParams_() {}

}  // namespace uking::ai
