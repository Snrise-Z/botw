#include "Game/Actor/Action/actionStopASPlay.h"

namespace uking::action {

StopASPlay::StopASPlay(const InitArg& arg) : StopBase(arg) {}

void StopASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);

    if (mASName_s.isEmpty())
        return;

    playAS(mASName_s.cstr(), *mIsIgnoreSame_s, 0, 0, -1.0f);
}

void StopASPlay::leave_() {}

void StopASPlay::loadParams_() {
    auto* as_name = &mASName_s;
    auto* is_ignore_same = &mIsIgnoreSame_s;
    getStaticParam(as_name, "ASName");
    getStaticParam(is_ignore_same, "IsIgnoreSame");
    StopBase::loadParams_();
}

void StopASPlay::calc_() {
    StopBase::calc_();
}

}  // namespace uking::action
