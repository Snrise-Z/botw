#include "Game/Actor/Action/actionWaitWhileCreatingOwnedHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::action {

WaitWhileCreatingOwnedHorse::WaitWhileCreatingOwnedHorse(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

WaitWhileCreatingOwnedHorse::~WaitWhileCreatingOwnedHorse() = default;

bool WaitWhileCreatingOwnedHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitWhileCreatingOwnedHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaitWhileCreatingOwnedHorse::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitWhileCreatingOwnedHorse::loadParams_() {}

void WaitWhileCreatingOwnedHorse::calc_() {
    auto* horse_mgr = act::HorseMgr::instance();
    if (!horse_mgr) {
        setFailed();
        return;
    }

    // Keep waiting until the owned horse has been created.
    if (horse_mgr->isCreatingActiveHorse())
        return;

    horse_mgr->setActiveHorseBeingCreated();
    setFinished();
}

}  // namespace uking::action
