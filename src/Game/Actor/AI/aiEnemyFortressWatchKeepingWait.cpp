#include "Game/Actor/AI/aiEnemyFortressWatchKeepingWait.h"

namespace uking::ai {

namespace {

// Bits of EnemyFortressChatHelper::mFlags.
constexpr u8 cBlockedFlag = EnemyFortressChatHelper::Blocked;
constexpr u8 cEatActiveFlag = EnemyFortressChatHelper::EatActive;

}  // namespace

EnemyFortressWatchKeepingWait::EnemyFortressWatchKeepingWait(const InitArg& arg)
    : EnemyWatchKeepingWait(arg), mChatHelper(arg, this) {}

EnemyFortressWatchKeepingWait::~EnemyFortressWatchKeepingWait() = default;

bool EnemyFortressWatchKeepingWait::isChangeable() const {
    if (getCurrentChild()->isChangeable())
        return true;
    if ((mChatHelper.mFlags & cBlockedFlag) != 0)
        return true;
    return isCurrentChild("サボり");
}

bool EnemyFortressWatchKeepingWait::init_(sead::Heap* heap) {
    if (!EnemyWatchKeepingWait::init_(heap))
        return false;
    return mChatHelper.init(heap);
}

void EnemyFortressWatchKeepingWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mChatHelper.enter();
    EnemyWatchKeepingWait::enter_(params);
}

void EnemyFortressWatchKeepingWait::calc_() {
    mChatHelper.calc();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        mChatHelper.mFlags &= ~cEatActiveFlag;

        const int state = mChatHelper.updateChildState();
        if (state == 1)
            return;
        if (state == 2) {
            changeToStandbyChild();
            return;
        }
    } else if (child->isChangeable()) {
        const int state = mChatHelper.handleReceivedMessagesMaybe();
        if (state == 1)
            return;
        if (state == 2) {
            changeToStandbyChild();
            return;
        }
    }

    EnemyWatchKeepingWait::calc_();
}

void EnemyFortressWatchKeepingWait::leave_() {
    EnemyWatchKeepingWait::leave_();
    mChatHelper.leave();
}

void EnemyFortressWatchKeepingWait::loadParams_() {
    EnemyWatchKeepingWait::loadParams_();
    mChatHelper.loadParams();
}

bool EnemyFortressWatchKeepingWait::handleMessage_(const ksys::Message& message) {
    return mChatHelper.handleMessage(message);
}

}  // namespace uking::ai
