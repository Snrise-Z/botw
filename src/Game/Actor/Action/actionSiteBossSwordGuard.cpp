#include "Game/Actor/Action/actionSiteBossSwordGuard.h"

namespace uking::action {

SiteBossSwordGuard::SiteBossSwordGuard(const InitArg& arg) : Guard(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
SiteBossSwordGuard::~SiteBossSwordGuard() {
    asm("");
}

bool SiteBossSwordGuard::init_(sead::Heap* heap) {
    return Guard::init_(heap);
}

void SiteBossSwordGuard::enter_(ksys::act::ai::InlineParamPack* params) {
    Guard::enter_(params);
}

void SiteBossSwordGuard::leave_() {
    Guard::leave_();
}

void SiteBossSwordGuard::loadParams_() {
    Guard::loadParams_();
}

void SiteBossSwordGuard::calc_() {
    Guard::calc_();
}

}  // namespace uking::action
