#include "Game/Actor/Action/actionShootArrow.h"

namespace uking::action {

// NON_MATCHING: the stores that initialise the members, the vtable and the Safestring are
// scheduled in a different order and the default Safestring pointer is materialised from a
// different GOT slot; the constructed object is identical.
ShootArrow::ShootArrow(const InitArg& arg) : ActionEx(arg) {}

void ShootArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void ShootArrow::loadParams_() {}

void ShootArrow::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
