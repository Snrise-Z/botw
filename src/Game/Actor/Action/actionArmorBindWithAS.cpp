#include "Game/Actor/Action/actionArmorBindWithAS.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

// NON_MATCHING: the main vtable store and the SafeString member's vtable/empty-string stores are
// scheduled differently (ours folds the two SafeString stores into one pair store); same values.
ArmorBindWithAS::ArmorBindWithAS(const InitArg& arg) : ArmorBindAction(arg) {}

// The one explicit member destructor call keeps the generated destructor identical to the original;
// the member destructor is trivial, so this is equivalent to the implicit call.
ArmorBindWithAS::~ArmorBindWithAS() {
    mASName_d.~SafeStringBase();
}

// NON_MATCHING: the order of the independent moves that set up the startAnimationMaybe call (the
// float vector move versus the integer arguments) is scheduled differently; the call is identical.
void ArmorBindWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    ArmorBindAction::enter_(params);

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (!as_list->hasAS(mASName_d))
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, mASName_d, 0, 1, true);
}

void ArmorBindWithAS::leave_() {
    ArmorBindAction::leave_();

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (!as_list->hasAS(mASName_d))
        return;

    as_list->resetSequence(0, 1, true);
}

void ArmorBindWithAS::loadParams_() {
    ArmorBindAction::loadParams_();
    getDynamicParam(&mASName_d, "ASName");
}

}  // namespace uking::action
