#include "Game/Actor/Event/Action/actionEventAutoSaveAction.h"
#include "KingSystem/GameData/gdtSaveMgr.h"

namespace uking::action {

EventAutoSaveAction::EventAutoSaveAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventAutoSaveAction::~EventAutoSaveAction() = default;

bool EventAutoSaveAction::oneShot_() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    auto* delegate = save_mgr->getRequestAutoSaveDelegate();
    if (!delegate)
        return false;

    return delegate->invoke(true, false);
}

}  // namespace uking::action
