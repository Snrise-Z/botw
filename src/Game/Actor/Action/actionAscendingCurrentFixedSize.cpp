#include "Game/Actor/Action/actionAscendingCurrentFixedSize.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AscendingCurrentFixedSize::AscendingCurrentFixedSize(const InitArg& arg) : AscendingCurrent(arg) {}

AscendingCurrentFixedSize::~AscendingCurrentFixedSize() = default;

bool AscendingCurrentFixedSize::init_(sead::Heap* heap) {
    if (!AscendingCurrent::init_(heap))
        return false;

    if (*mDisableInDemo_s)
        mWindBox.setDisableInDemo(true);

    return true;
}

void AscendingCurrentFixedSize::enter_(ksys::act::ai::InlineParamPack* params) {
    AscendingCurrent::enter_(params);
    mFlags.set(Flag::Changeable);
}

void AscendingCurrentFixedSize::leave_() {
    AscendingCurrent::leave_();
}

void AscendingCurrentFixedSize::loadParams_() {
    AscendingCurrent::loadParams_();
    getStaticParam(&mDisableInDemo_s, "DisableInDemo");
    getStaticParam(&mSize_s, "Size");
}

void AscendingCurrentFixedSize::calc_() {
    AscendingCurrent::calc_();
}

void AscendingCurrentFixedSize::getCurrentSize(sead::Vector3f* out) {
    out->set(*mSize_s);
}

void AscendingCurrentFixedSize::getCurrentMtx(sead::Matrix34f* out) {
    *out = getActor()->getMtx();
}

}  // namespace uking::action
