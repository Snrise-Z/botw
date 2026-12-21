#include "Game/Actor/Action/actionDeletePorchItemIncludeEquip.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/UI/uiPauseMenuDataMgr.h"

namespace uking::action {

DeletePorchItemIncludeEquip::DeletePorchItemIncludeEquip(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DeletePorchItemIncludeEquip::~DeletePorchItemIncludeEquip() = default;

bool DeletePorchItemIncludeEquip::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DeletePorchItemIncludeEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsItemRemoved = false;
    const s32 delete_num = *mDeleteNum_d;

    if (delete_num == 0) {
        mIsItemRemoved = true;
        return;
    }

    auto* data_mgr = uking::ui::PauseMenuDataMgr::instance();
    if (!data_mgr)
        return;

    // A positive DeleteNum removes that many items, a negative one removes the absolute value.
    const s32 count = delete_num > 0 ? -delete_num : delete_num;
    if (!data_mgr->checkAddOrRemoveItem(mPorchItemName_d, count, true))
        return;

    mIsItemRemoved = true;
    mIncludeEquipped = true;
    data_mgr->increasePouchNum(mPorchItemName_d, count, &mIncludeEquipped, nullptr);
}

void DeletePorchItemIncludeEquip::leave_() {
    ksys::act::ai::Action::leave_();
}

void DeletePorchItemIncludeEquip::loadParams_() {
    getDynamicParam(&mDeleteNum_d, "DeleteNum");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

void DeletePorchItemIncludeEquip::calc_() {
    if (!mIsItemRemoved)
        return setFailed();

    if (mIncludeEquipped) {
        if (!uking::act::CreatePlayerEquipActorMgr::instance()->areAllWeaponActorsReady())
            return;

        if (auto* player = uking::act::PlayerInfo::instance()->getPlayer()) {
            player->mEquipChangeLock.lock();
            player->mFlags |= 0x20;
            player->mEquipChangeLock.unlock();
        }
    }

    setFinished();
}

}  // namespace uking::action
