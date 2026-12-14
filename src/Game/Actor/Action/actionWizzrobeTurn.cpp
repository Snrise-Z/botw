#include "Game/Actor/Action/actionWizzrobeTurn.h"

namespace uking::action {

WizzrobeTurn::WizzrobeTurn(const InitArg& arg) : HoverTurn(arg) {}

WizzrobeTurn::~WizzrobeTurn() = default;

bool WizzrobeTurn::init_(sead::Heap* heap) {
    return HoverTurn::init_(heap);
}

void WizzrobeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    HoverTurn::enter_(params);
}

void WizzrobeTurn::leave_() {
    HoverTurn::leave_();
}

void WizzrobeTurn::loadParams_() {
    HoverTurn::loadParams_();
    getStaticParam(&mIsWaitASFinish_s, "IsWaitASFinish");
    getStaticParam(&mSucEndWithASFinish_s, "SucEndWithASFinish");
}

void WizzrobeTurn::calc_() {
    HoverTurn::calc_();
    if (*mSucEndWithASFinish_s && isFinishedAS(0, 0))
        setFinished();
}

bool WizzrobeTurn::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return canFinish();
}

bool WizzrobeTurn::canFinish() const {
    if (*mIsWaitASFinish_s)
        return const_cast<WizzrobeTurn*>(this)->isFinishedAS(0, 0);
    return true;
}

}  // namespace uking::action
