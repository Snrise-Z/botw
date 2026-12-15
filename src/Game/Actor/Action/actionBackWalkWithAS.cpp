#include "Game/Actor/Action/actionBackWalkWithAS.h"

namespace uking::action {

BackWalkWithAS::BackWalkWithAS(const InitArg& arg) : NormalBackWalk(arg) {}

BackWalkWithAS::~BackWalkWithAS() {
    // Without an optimization barrier the compiler folds this destructor into the base
    // class's and drops the vtable pointer store; the original emits it.
    asm("");
}

void BackWalkWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    NormalBackWalk::enter_(params);

    if (mASName_s.isEmpty())
        return;

    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void BackWalkWithAS::loadParams_() {
    NormalBackWalk::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void BackWalkWithAS::calc_() {
    NormalBackWalk::calc_();
    finishIfASDone();
}

void BackWalkWithAS::finishIfASDone() {
    if (!isFinishedAS(0, 0))
        return;

    if (mASName_s.isEmpty())
        return;

    setFinished();
}

}  // namespace uking::action
