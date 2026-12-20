#include "Game/Actor/Action/actionSwimMoveOneTimeAS.h"

namespace uking::action {

SwimMoveOneTimeAS::SwimMoveOneTimeAS(const InitArg& arg) : SwimMoveBase(arg) {}

// NON_MATCHING: codegen only. SwimMoveBase's destructor is defined out of line, so this build
// emits a call to it instead of inlining it as the original does; the destruction order is
// identical.
SwimMoveOneTimeAS::~SwimMoveOneTimeAS() = default;

bool SwimMoveOneTimeAS::init_(sead::Heap* heap) {
    return SwimMoveBase::init_(heap);
}

void SwimMoveOneTimeAS::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimMoveBase::enter_(params);

    playAS(mASName_s.cstr(), *mIsIgnoreSameKey_s, 0, 0, -1.0f);
}

void SwimMoveOneTimeAS::leave_() {
    SwimMoveBase::leave_();
}

void SwimMoveOneTimeAS::loadParams_() {
    SwimMoveBase::loadParams_();
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

void SwimMoveOneTimeAS::calc_() {
    SwimMoveBase::calc_();

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
