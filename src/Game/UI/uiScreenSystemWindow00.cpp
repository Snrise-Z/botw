#include "Game/UI/uiScreenSystemWindow00.h"

#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_Pane.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace uking::ui {

namespace {

/// The message set that the window's button and text messages are looked up in.
const sead::SafeString sMessageSet("LayoutMsg/SystemWindow_00");

}  // namespace

// NON_MATCHING: codegen only; the two secondary vtable pointers are materialised with offsets
// 0x10 lower because the base class's declared virtual function list is incomplete. The primary
// vtable pointer and all the member stores are identical.
ScreenSystemWindow00::ScreenSystemWindow00() {}

ScreenSystemWindow00::~ScreenSystemWindow00() {}

// NON_MATCHING: codegen only; the compiler emits the two mode comparisons in the opposite order,
// the value that is selected is the same.
void ScreenSystemWindow00::setupOneButtonLayout(const eui::MessageString& text,
                                                const eui::MessageString& button) {
    mDecideButtonIndex = 0x58;
    mCancelButtonIndex = (mMode == 12 || mMode == 10) ? 0x59 : 0x58;

    mTypeAnimator->Stop(0.0f);

    if (mRootLayout != nullptr && mButtonC00Layout != nullptr) {
        setWidgetString_0(mRootLayout, "T_Text_00", text);
        setWidgetString_0(mButtonC00Layout, "T_Btn_00", button);
    }

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(false);
        mButtonR00->SetActive(false);
        mButtonC00->SetActive(true);
        mButton00->SetActive(false);
        mButton01->SetActive(false);
        mButton02->SetActive(false);
        mButton03->SetActive(false);
    }
}

void ScreenSystemWindow00::setupTwoButtonLayout(const eui::MessageString& text,
                                                const eui::MessageString& button1,
                                                const eui::MessageString& button2) {
    mDecideButtonIndex = 0x59;
    mCancelButtonIndex = 0x59;

    mTypeAnimator->Stop(1.0f);

    if (mRootLayout != nullptr && mButtonL00Layout != nullptr && mButtonR00Layout != nullptr) {
        setWidgetString_0(mRootLayout, "T_Text_00", text);
        setWidgetString_0(mButtonL00Layout, "T_Btn_00", button1);
        setWidgetString_0(mButtonR00Layout, "T_Btn_00", button2);
    }

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(true);
        mButtonR00->SetActive(true);
        mButtonC00->SetActive(false);
        mButton00->SetActive(false);
        mButton01->SetActive(false);
        mButton02->SetActive(false);
        mButton03->SetActive(false);
    }
}

// NON_MATCHING: purely codegen differences. The two inventory cases (modes 2/3 and 4/13) and the
// case 9 epilogue block are laid out in a different order, but the same instructions are emitted.
void ScreenSystemWindow00::setupButtonsForModeWithDefaultMsg(s32 mode,
                                                             const sead::SafeString& defaultMsg,
                                                             PouchItem* item) {
    mDecideButtonPressed = false;
    mCancelButtonPressed = false;
    mDecideButtonIndex = -1;
    mCancelButtonIndex = -1;
    mItem = nullptr;

    mButtonC00->PlayDisableAnim(false);

    if (nn::ui2d::Pane* pane = findPane_("N_TypeBtn_00"))
        pane->Show();

    mMode = mode;

    switch (mode) {
    case 0: {
        sead::FixedSafeString<64> textId("0019");
        sead::FixedSafeString<64> buttonId("0004");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 1: {
        sead::FixedSafeString<64> textId("0030");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 2:
    case 3:
        updateInventoryItemCommandButtonsByItemType(item->getName(), item);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 4:
    case 13:
        updateInventoryUnequippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 5:
        updateInventoryEquippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 6:
        updateInventoryFlashbackItemCommandButtons();
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 7: {
        sead::FixedSafeString<64> textId("0058");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0059");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 8: {
        sead::FixedSafeString<64> textId("0062");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0063");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 9: {
        sead::FixedSafeString<64> textId("0064");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0065");
        if (ksys::aoc::Manager::instance()->getVersion() == 0)
            textId.format("0068");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 10: {
        sead::FixedSafeString<64> textId("0066");
        sead::FixedSafeString<64> buttonId("0067");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 11: {
        sead::FixedSafeString<64> textId("0069");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 12: {
        sead::FixedSafeString<64> textId("0074");
        sead::FixedSafeString<64> buttonId("0031");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 14: {
        sead::FixedSafeString<64> textId("0075");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    default:
        break;
    }

    if (mTypeAnimator) {
        const f32 frame = mTypeAnimator->mFrame;
        if (frame == 0.0f || frame == 1.0f || frame == 2.0f) {
            mLayout->mAnimatorIn = mInLongAnimator;
            mLayout->mAnimatorOut = mOutLongAnimator;
        } else {
            mLayout->mAnimatorIn = mDefaultAnimatorIn;
            mLayout->mAnimatorOut = mDefaultAnimatorOut;
        }
    }
}

// NON_MATCHING: codegen only. The same calls are made with the same arguments in the same order,
// but the original keeps some of the flags in local stack slots and tests them one after another,
// while here the compiler keeps more of them in callee-saved registers and combines the boolean
// operands without branching; the shared tails of the message lookups are also laid out in a
// different order.
void ScreenSystemWindow00::updateInventoryUnequippedItemCommandButtons(
    const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);
    const PouchItemType item_type = PauseMenuDataMgr::getType(name, &iter);

    // Whether the player is in a state that allows equipment changes. False if there is no player.
    bool equip_change_allowed = false;
    // Whether the player's state blocks the weapon commands. True if there is no player.
    bool weapon_commands_blocked = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer()) {
            equip_change_allowed = !player->isEquipChangeBlocked();
            weapon_commands_blocked =
                isPouchItemWeapon(item_type) && (player->mPlayerFlags5 & 0x4) != 0;
        }
    }

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(false);
        mButtonR00->SetActive(false);
        mButtonC00->SetActive(false);
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x9723a5b4)) {
        // The item cannot be equipped, so only the "do nothing" and cancel commands are shown.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0048");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
            mButton03 == nullptr)
            return;

        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);
        mButton01->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
        return;
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x4cda771b)) {
        // The item can be put down; the command is only available when the player is allowed to
        // carry another item.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        bool can_carry = false;
        auto* player = player_info != nullptr ? player_info->getPlayer() : nullptr;
        if (player != nullptr) {
            can_carry = !player->isInHoldBlockingState();
            // The original queries this flag without using the result.
            player->isUsingRuneMaybe();
        }

        bool carry_blocked = true;
        if (PauseMenuDataMgr::instance()->getItemCount(name, true) != 0 && can_carry &&
            PauseMenuDataMgr::instance()->canGrabAnotherItem() &&
            !(iter.isValid() && info_data->hasTag(iter, 0x80e484a4)))
            carry_blocked = isOpenedMessageGet();

        const bool carry_prohibited = ksys::gdt::getFlag_CarryProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0071");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
            mButton03 == nullptr)
            return;

        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);

        bool cannot_save = false;
        bool too_far_from_save_pos = false;
        bool in_water = false;
        if (auto* save_check_player = player_info != nullptr ? player_info->getPlayer() : nullptr) {
            ksys::phys::SphereCast cast(
                ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::HitAll, nullptr,
                0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, 0.35f,
                sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

            const sead::Vector3f pos = save_check_player->getMtx().getTranslation();

            sead::Vector3f save_pos(0.0f, 0.0f, 0.0f);
            ksys::gdt::getFlag_PlayerSavePos(&save_pos, false);

            // Cast down around the save position to check that the player is on the ground.
            cast.setStartAndEnd(save_pos + sead::Vector3f(0.0f, 1.45f, 0.0f),
                                save_pos + sead::Vector3f(0.0f, 0.45f, 0.0f));

            auto* contact_point_info = cast.getContactPointInfo();
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundRough);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundSmooth);

            ksys::phys::ShapeCast& shape_cast = cast;
            cannot_save = shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);

            const f32 dx = pos.x - save_pos.x;
            const f32 dz = pos.z - save_pos.z;
            too_far_from_save_pos = dx * dx + dz * dz > 1600.0f;

            // Cast down through the player to check that they are not standing in water.
            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            query.setStartAndEnd(pos + sead::Vector3f(0.0f, 1.8f, 0.0f), pos);
            query.enableLayer(ksys::phys::ContactLayer::EntityWater);
            in_water = query.worldRayCast(ksys::phys::ContactLayerType::Entity);
        }

        bool disabled = true;
        if (!carry_blocked && !carry_prohibited) {
            if (StageInfo::getCurrentMapType() == "MainField") {
                if (!cannot_save && !too_far_from_save_pos && !in_water)
                    disabled = ksys::gdt::isSaveProhibited();
            }
        }

        mButton01->PlayDisableAnim(disabled);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
        return;
    }

    if (item_type > PouchItemType::Shield || item_type == PouchItemType::Arrow) {
        // Items that cannot be equipped only have two commands.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0027");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
            mButton03 == nullptr)
            return;

        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);
        mButton01->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
        return;
    }

    // Weapons that can be equipped get an additional command.
    mTypeAnimator->Stop(6.0f);
    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);
    bool trash_prohibited = ksys::gdt::getFlag_TrashProhibition(false) || isOpenedMessageGet();
    const bool cannot_be_dropped = iter.isValid() && info_data->hasTag(iter, 0x4850af43);

    if (isPlayerWeaponOneHitObliterator()) {
        if (name == "Weapon_Sword_502") {
            change_equip_prohibited = true;
            trash_prohibited = true;
        } else if (item_type == PouchItemType::Sword) {
            change_equip_prohibited = true;
        }
    }

    eui::MessageString msg;
    sead::FixedSafeString<6> text_id("0027");
    sead::FixedSafeString<6> button1_id("0029");
    sead::FixedSafeString<6> button2_id("0004");
    getMessage(sMessageSet, text_id, msg);
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button1_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button2_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
        mButton03 == nullptr)
        return;

    mButton03->SetActive(false);
    mButton02->SetActive(true);
    mButton02->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
    mButton01->SetActive(true);
    mButton01->PlayDisableAnim(weapon_commands_blocked || cannot_be_dropped || trash_prohibited ||
                               !equip_change_allowed);
    mButton00->SetActive(true);
    mButton00->PlayDisableAnim(false);
}

void ScreenSystemWindow00::updateInventoryItemCommandButtonsByItemType(const sead::SafeString& name,
                                                                       PouchItem* item) {
    mItem = item;
    mIsFoodItem = false;

    const PouchItemType item_type = PauseMenuDataMgr::getType(name, nullptr);
    switch (item_type) {
    case PouchItemType::Material:
        updateInventoryMaterialCommandButtons(name);
        break;
    case PouchItemType::Food:
        if (ksys::act::InfoData::instance()->hasTag(name.cstr(), 0x812ee444)) {
            updateInventoryRoastFoodCommandButtons(name);
        } else {
            mIsFoodItem = true;
            updateInventoryFoodCommandButtons(name);
        }
        break;
    default:
        updateInventoryOtherItemCommandButtons(name);
        break;
    }

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(false);
        mButtonR00->SetActive(false);
        mButtonC00->SetActive(false);
    }
}

// NON_MATCHING: codegen only. The same calls are made with the same arguments in the same order,
// but the compiler keeps the flags in different registers and branches on the already-computed
// weapon-block flag instead of combining all of the operands without branching; that also costs
// one extra instruction.
void ScreenSystemWindow00::updateInventoryEquippedItemCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);
    const PouchItemType item_type = PauseMenuDataMgr::getType(name, &iter);

    // Whether the player is in a state that allows equipment changes. False if there is no player.
    bool equip_change_allowed = false;
    // Whether the player's state blocks the weapon commands. True if there is no player.
    bool weapon_commands_blocked = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer()) {
            equip_change_allowed = !player->isEquipChangeBlocked();
            weapon_commands_blocked =
                isPouchItemWeapon(item_type) && (player->mPlayerFlags5 & 0x4) != 0;
        }
    }

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(false);
        mButtonR00->SetActive(false);
        mButtonC00->SetActive(false);
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x9723a5b4)) {
        // The item cannot be equipped, so only the "do nothing" and cancel commands are shown.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0049");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
            mButton03 == nullptr)
            return;

        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);
        mButton01->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
        return;
    }

    if (item_type > PouchItemType::Shield || item_type == PouchItemType::Arrow) {
        // Items that cannot be equipped only have two commands.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0028");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
            mButton03 == nullptr)
            return;

        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);
        mButton01->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
        return;
    }

    // Weapons that can be equipped get an additional command.
    mTypeAnimator->Stop(6.0f);
    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);
    bool trash_prohibited = ksys::gdt::getFlag_TrashProhibition(false) || isOpenedMessageGet();
    const bool cannot_be_dropped = iter.isValid() && info_data->hasTag(iter, 0x4850af43);

    if (isPlayerWeaponOneHitObliterator()) {
        if (name == "Weapon_Sword_502") {
            change_equip_prohibited = true;
            trash_prohibited = true;
        } else if (item_type == PouchItemType::Sword) {
            change_equip_prohibited = true;
        }
    }

    eui::MessageString msg;
    sead::FixedSafeString<6> text_id("0028");
    sead::FixedSafeString<6> button1_id("0029");
    sead::FixedSafeString<6> button2_id("0004");
    getMessage(sMessageSet, text_id, msg);
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button1_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button2_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButton00 == nullptr || mButton01 == nullptr || mButton02 == nullptr ||
        mButton03 == nullptr)
        return;

    mButton03->SetActive(false);
    mButton02->SetActive(true);
    mButton02->PlayDisableAnim(weapon_commands_blocked || change_equip_prohibited);
    mButton01->SetActive(true);
    mButton01->PlayDisableAnim(weapon_commands_blocked || cannot_be_dropped || trash_prohibited ||
                               !equip_change_allowed);
    mButton00->SetActive(true);
    mButton00->PlayDisableAnim(false);
}

void ScreenSystemWindow00::updateInventoryFlashbackItemCommandButtons() {
    sead::FixedSafeString<64> text_id("0054");
    sead::FixedSafeString<64> button_id("0004");

    eui::MessageString text;
    eui::MessageString button;
    getMessage(sMessageSet, text_id, text);
    getMessage(sMessageSet, button_id, button);

    mDecideButtonIndex = 0x5c;
    mCancelButtonIndex = 0x5b;
    mTypeAnimator->Stop(8.0f);

    if (mButton01Layout != nullptr && mButton00Layout != nullptr) {
        setWidgetString_0(mButton01Layout, "T_Btn_00", text);
        setWidgetString_0(mButton00Layout, "T_Btn_00", button);
    }

    const bool flashback_demo_prohibited = ksys::gdt::getFlag_PlayFlashbackDemoProhibition(false);

    if (mButtonL00 != nullptr && mButtonR00 != nullptr && mButtonC00 != nullptr) {
        mButtonL00->SetActive(false);
        mButtonR00->SetActive(false);
        mButtonC00->SetActive(false);
        mButton03->SetActive(false);
        mButton02->SetActive(false);
        mButton01->SetActive(true);
        mButton01->PlayDisableAnim(flashback_demo_prohibited);
        mButton00->SetActive(true);
        mButton00->PlayDisableAnim(false);
    }
}

}  // namespace uking::ui
