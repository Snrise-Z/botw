#include "Game/Actor/Action/actionActionWithAS.h"

namespace uking::action {

ActionWithAS::ActionWithAS(const InitArg& arg) : StopBase(arg) {}

bool ActionWithAS::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    return isFinishedAS(0, 0);
}

void ActionWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    mFlags.reset(Flag::Changeable);
}

void ActionWithAS::calc_() {
    StopBase::calc_();
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
