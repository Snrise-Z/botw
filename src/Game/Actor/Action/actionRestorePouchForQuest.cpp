#include "Game/Actor/Action/actionRestorePouchForQuest.h"

#include "Game/UI/uiPauseMenuDataMgr.h"

namespace uking::action {

RestorePouchForQuest::RestorePouchForQuest(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RestorePouchForQuest::~RestorePouchForQuest() = default;

bool RestorePouchForQuest::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RestorePouchForQuest::loadParams_() {}

bool RestorePouchForQuest::oneShot_() {
    ui::restorePouchForQuest();
    return true;
}

}  // namespace uking::action
