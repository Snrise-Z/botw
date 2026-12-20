#include "Game/Actor/Action/actionDgnObjDLCSpurGearB01.h"

#include "KingSystem/Physics/System/physSystem.h"

namespace uking::action {

DgnObjDLCSpurGearB01::DgnObjDLCSpurGearB01(const InitArg& arg) : GearRotate(arg) {}

DgnObjDLCSpurGearB01::~DgnObjDLCSpurGearB01() = default;

bool DgnObjDLCSpurGearB01::init_(sead::Heap* heap) {
    return GearRotate::init_(heap);
}

void DgnObjDLCSpurGearB01::enter_(ksys::act::ai::InlineParamPack* params) {
    GearRotate::enter_(params);
    mUnpausedBaseVec = mPrevBaseVec;
}

void DgnObjDLCSpurGearB01::leave_() {
    GearRotate::leave_();
}

void DgnObjDLCSpurGearB01::loadParams_() {
    GearRotate::loadParams_();
}

// NON_MATCHING: the compiler copies the three words of the vector with one paired store instead
// of three separate ones (and if the simulation is paused it also writes the value it just read
// back); codegen only, the values stored and the conditions are identical.
void DgnObjDLCSpurGearB01::calc_() {
    GearRotate::calc_();

    // GearRotate::calc_() refreshes mPrevBaseVec from the actor's transform. While the physics
    // simulation is paused the gear cannot turn, so the stop check has to keep comparing against
    // the base from the last frame the simulation was running.
    sead::Vector3f base_vec;
    if (ksys::phys::System::instance()->isPaused()) {
        base_vec = mUnpausedBaseVec;
        mPrevBaseVec = base_vec;
    } else {
        base_vec = mPrevBaseVec;
    }
    mUnpausedBaseVec = base_vec;
}

}  // namespace uking::action
