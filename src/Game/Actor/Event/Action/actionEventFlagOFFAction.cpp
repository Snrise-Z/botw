#include "Game/Actor/Event/Action/actionEventFlagOFFAction.h"

#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventFlagOFFAction::EventFlagOFFAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventFlagOFFAction::~EventFlagOFFAction() = default;

bool EventFlagOFFAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventFlagOFFAction::loadParams_() {
    getDynamicParam(&mFlagName_d, "FlagName");
}

bool EventFlagOFFAction::oneShot_() {
    auto* gdt = ksys::gdt::Manager::instance();
    sead::FixedSafeString<256> message;
    const ksys::gdt::FlagHandle handle = gdt->getBoolHandle(mFlagName_d);
    if (handle == ksys::gdt::InvalidHandle) {
        message.format("無効なフラグ名です。");
        return true;
    }

    bool value = false;
    if (gdt->getBool(handle, &value, true) && !value)
        return true;

    if (!gdt->setBoolNoCheck(false, handle))
        message.format("「一度しか変更しない」になっていないか確認してください。");

    return true;
}

}  // namespace uking::action
