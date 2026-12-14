#include "Game/Actor/Action/actionSetFlag.h"

#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

SetFlag::SetFlag(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetFlag::~SetFlag() = default;

bool SetFlag::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetFlag::oneShot_() {
    auto* mgr = ksys::gdt::Manager::instance();

    sead::FixedSafeString<256> message;

    makeGetFlagName();
    const sead::SafeString& name = *getFlagName();

    const auto handle = mgr->getBoolHandle(name);
    if (handle == ksys::gdt::InvalidHandle) {
        message.format("無効なフラグ名です。");
        return true;
    }

    bool value = false;
    if (mgr->getBool(handle, &value, true) && value)
        return true;

    if (!mgr->setBoolNoCheck(true, handle))
        message.format("「一度しか変更しない」になっていないか確認してください。");

    return true;
}

void SetFlag::loadParams_() {}

}  // namespace uking::action
