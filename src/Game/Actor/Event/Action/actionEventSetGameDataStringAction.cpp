#include "Game/Actor/Event/Action/actionEventSetGameDataStringAction.h"

#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventSetGameDataStringAction::EventSetGameDataStringAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventSetGameDataStringAction::~EventSetGameDataStringAction() = default;

bool EventSetGameDataStringAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetGameDataStringAction::oneShot_() {
    auto* mgr = ksys::gdt::Manager::instance();
    const sead::SafeString& name = mGameDataStringName_d;
    return mgr->setStrNoCheck(mValue_d.cstr(), name);
}

void EventSetGameDataStringAction::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mValue_d, "Value");
}

}  // namespace uking::action
