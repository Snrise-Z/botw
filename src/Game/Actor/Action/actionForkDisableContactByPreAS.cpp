#include "Game/Actor/Action/actionForkDisableContactByPreAS.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkDisableContactByPreAS::ForkDisableContactByPreAS(const InitArg& arg)
    : ForkDisableContact(arg) {}

// The parameter names are destroyed explicitly so that the compiler emits the vtable reset that
// the original destructor performs as well. The strings themselves require no cleanup.
ForkDisableContactByPreAS::~ForkDisableContactByPreAS() {
    for (s32 i = 0; i < 5; ++i)
        mPreASName[i].sead::SafeStringBase<char>::~SafeStringBase();
}

bool ForkDisableContactByPreAS::init_(sead::Heap* heap) {
    return ForkDisableContact::init_(heap);
}

void ForkDisableContactByPreAS::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkDisableContact::enter_(params);

    mTimer = {};
    mShouldEnableContacts = false;

    auto* as_list = getActor()->getASList();
    if (!as_list)
        return;

    sead::SafeString current_name;
    if (as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying)) {
        if (const sead::SafeString* name = as_list->getPlayingASName(0, 0))
            current_name = *name;
    } else {
        current_name = as_list->getCurrentASName(0, 0);
    }

    if (current_name.isEmpty())
        return;

    for (s32 i = 0; i < 5; ++i) {
        if (mPreASName[i].isEmpty())
            return;

        if (current_name == mPreASName[i]) {
            mShouldEnableContacts = true;
            mTimer.reset(*mDisableTime_s);
            return;
        }
    }
}

void ForkDisableContactByPreAS::leave_() {
    ForkDisableContact::leave_();
}

// NON_MATCHING: the formatted parameter name is built by the library's out-of-line
// SafeString::format() call, whereas the original inlines the print formatter; the strings that
// are built and the parameters that are read are identical.
void ForkDisableContactByPreAS::loadParams_() {
    ForkDisableContact::loadParams_();
    getStaticParam(&mDisableTime_s, "DisableTime");

    sead::FixedSafeString<64> param_name;
    for (s32 i = 0; i < 5; ++i) {
        param_name.format("PreASName%d", i);
        getStaticParam(&mPreASName[i], param_name);
    }
}

void ForkDisableContactByPreAS::calc_() {
    ForkDisableContact::calc_();
    mShouldEnableContacts = false;
    mTimer.update();
}

bool ForkDisableContactByPreAS::shouldEnableContacts() const {
    return mShouldEnableContacts;
}

bool ForkDisableContactByPreAS::shouldKeepContactsEnabled() const {
    return !(mTimer.value <= sead::Mathf::epsilon());
}

}  // namespace uking::action