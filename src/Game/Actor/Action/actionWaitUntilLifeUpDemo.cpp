#include "Game/Actor/Action/actionWaitUntilLifeUpDemo.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

WaitUntilLifeUpDemo::WaitUntilLifeUpDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitUntilLifeUpDemo::~WaitUntilLifeUpDemo() = default;

bool WaitUntilLifeUpDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitUntilLifeUpDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaitUntilLifeUpDemo::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitUntilLifeUpDemo::loadParams_() {}

void WaitUntilLifeUpDemo::calc_() {
    if (isFinished())
        return;
    if (isFailed())
        return;

    if (ui::isHeartGaugeDemoPlaying())
        return;
    if (ui::isMainScreen3DGaugeUpDemoPlaying())
        return;

    setFinished();
    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
