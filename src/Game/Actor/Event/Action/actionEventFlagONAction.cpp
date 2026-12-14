#include "Game/Actor/Event/Action/actionEventFlagONAction.h"

#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventFlagONAction::EventFlagONAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventFlagONAction::~EventFlagONAction() = default;

bool EventFlagONAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventFlagONAction::loadParams_() {
    getDynamicParam(&mFlagName_d, "FlagName");
}

// NON_MATCHING: identical logic; clang materialises the boolean return value once at the join
// point instead of branching to a shared early-return block (codegen only).
bool EventFlagONAction::oneShot_() {
    auto* gdt = ksys::gdt::Manager::instance();
    sead::FixedSafeString<256> message;
    const ksys::gdt::FlagHandle handle = gdt->getBoolHandle(mFlagName_d);
    if (handle == ksys::gdt::InvalidHandle) {
        message.format("無効なフラグ名です。");
        return false;
    }

    bool value = false;
    if (gdt->getBool(handle, &value, true) && value)
        return true;
    if (gdt->setBoolNoCheck(true, handle))
        return true;

    message.format("「一度しか変更しない」になっていないか確認してください。");
    return false;
}

}  // namespace uking::action
