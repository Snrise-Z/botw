#include "Game/Actor/AI/behaviorNeckControlBase.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

NeckControlBase::NeckControlBase(const InitArg& arg) : Behavior(arg) {}

NeckControlBase::~NeckControlBase() = default;

bool NeckControlBase::init_(sead::Heap* heap) {
    return true;
}

void NeckControlBase::leave() {
    uking::ai::clearBoneControlLookAt(mActor);
}

// NON_MATCHING: the address of the offset parameter is computed after the bool lookup rather
// than kept in a saved register across it, reducing the stack frame by 16 bytes.
void NeckControlBase::loadParams() {
    getBool(&mIsUpdatePos, "IsUpdatePos");
    getF32(&mOffsetToTargetDirXZ, "OffsetToTargetDirXZ");
}

bool NeckControlBase::shouldStopLookAt() const {
    return false;
}

void NeckControlBase::calcLookAtPos(sead::Vector3f* pos) const {}

}  // namespace uking::behavior
