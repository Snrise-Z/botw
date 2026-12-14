#include "Game/Actor/Action/actionForkAlwaysOneColTgOff.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

ForkAlwaysOneColTgOff::ForkAlwaysOneColTgOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAlwaysOneColTgOff::~ForkAlwaysOneColTgOff() = default;

bool ForkAlwaysOneColTgOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAlwaysOneColTgOff::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::setTgtRigidBodyQueryOnlyByName(getActor(), mRigidBodyName_s);
    mFlags.set(Flag::Changeable);
}

void ForkAlwaysOneColTgOff::leave_() {
    uking::act::resetTgtBodyFromParamByName(getActor(), mRigidBodyName_s);
}

void ForkAlwaysOneColTgOff::loadParams_() {
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

void ForkAlwaysOneColTgOff::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
