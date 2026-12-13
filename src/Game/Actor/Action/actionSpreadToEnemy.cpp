#include "Game/Actor/Action/actionSpreadToEnemy.h"

namespace uking::action {

SpreadToEnemy::SpreadToEnemy(const InitArg& arg) : OnetimeStopASPlay(arg), mSender(*getActor()) {}

// NON_MATCHING: this destructor inherits the MessageSenderEnemyNotice codegen difference (see that
// header): the compiler recomputes the second payload-link address instead of keeping it in a
// callee-saved register, so a few instructions differ and the frame is slightly smaller.
SpreadToEnemy::~SpreadToEnemy() = default;

bool SpreadToEnemy::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void SpreadToEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void SpreadToEnemy::leave_() {
    OnetimeStopASPlay::leave_();
}

void SpreadToEnemy::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mSpreadDist_s, "SpreadDist");
}

void SpreadToEnemy::calc_() {
    OnetimeStopASPlay::calc_();
}

}  // namespace uking::action
