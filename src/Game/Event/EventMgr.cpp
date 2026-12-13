#include "Game/Event/EventMgr.h"

#include <basis/seadNew.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actCookResult.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Event/GameEventSystem.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtOrderParam.h"
#include "KingSystem/Game/gameEventSystem.h"
#include "KingSystem/System/ControllerEnableMgr.h"
#include "KingSystem/System/ControllerEnableRequester.h"
#include "KingSystem/System/DebugBoardTransceiverRef.h"

namespace uking::event {

namespace {

EventMgrDefaultEquipment sDefaultEquipment = {
    {},
    sead::SafeString("Weapon_Default_Bow"),
    sead::SafeString("Weapon_Default_Left"),
    sead::SafeString("Weapon_Default_Right"),
};

__attribute__((noinline)) void updateMenuStateAndCameraMode() {
    uking::ui::Manager::instance()->updateMenuStateAndCameraMode();
}

}  // namespace

// NON_MATCHING: the compiler schedules the singleton disposer store after the vtable setup
// instead of before it and emits one extra unused slot in the primary vtable; the sequence is
// otherwise equivalent.
SEAD_SINGLETON_DISPOSER_IMPL(EventMgr)

EventMgr::EventMgr() : mTransceiver(*this) {}

// NON_MATCHING: the compiler emits one extra unused slot in the primary vtable; the destructor
// sequence itself is equivalent.
EventMgr::~EventMgr() = default;

// NON_MATCHING: the compiler schedules the transceiver store and the debug board registration
// temporary differently; the sequence is equivalent.
void EventMgr::init(sead::Heap* heap) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return;

    mTxOnly =
        new (heap, alignof(ksys::MessageTransceiverTxOnly)) ksys::MessageTransceiverTxOnly(*this);
    uking::DebugBoardTransceiverRef transceiver_ref(mTransceiver);
    registerTransceiverToDebugBoardBroker1(mDebugBoardRef, transceiver_ref);
    manager->setActorFactory(new (heap, alignof(GameEventSystem)) GameEventSystem);
    ksys::game::setEventSystemQueryHandler(gameEventSystemQueryHandler);
}

// NON_MATCHING: the compiler branches to a local helper for the ui::Manager load instead of the
// outlined thunk the original uses; the sequence is equivalent.
void EventMgr::calc() {
    _30 = 0;
    mSpeakerInfo.updateActorPosition();
    applyEventNestingControlState();
    updateMenuStateAndCameraMode();
}

// NON_MATCHING: the compiler keeps the nesting level in a callee-saved register across the
// requester lookup; the sequence is equivalent.
void EventMgr::applyEventNestingControlState() {
    if (!mEventNestingControlState)
        return;

    const s32 index = mNestingLevel;
    if (static_cast<u32>(index) > 8) {
        mEventNestingControlState = false;
        return;
    }

    if (mDisableControllerEventCount >= 1) {
        if (auto* requester = uking::ControllerEnableRequester::instance())
            requester->setRequestState(1, false);
    } else if (mEnableControllerEventCount >= 1) {
        if (auto* requester = uking::ControllerEnableRequester::instance())
            requester->setRequestState(1, true);
    } else {
        if (auto* requester = uking::ControllerEnableRequester::instance()) {
            if (mRequestEnableState[index])
                requester->setRequestState(1, true);
            else
                requester->setRequestState(1, false);
        }
    }

    if (auto* mgr = uking::ControllerEnableMgr::instance()) {
        s32 i = index;
        if (i > 8)
            i = 0;
        mgr->setEnabled(1, mControllerEnabledState[i], 3);
    }

    mEventNestingControlState = false;
}

// NON_MATCHING: the compiler hoists the actor's virtual function pointer load out of the runtime
// type guard block; the sequence is equivalent.
void EventMgr::setCookResultItemFromOrderParam(ksys::act::Actor* actor,
                                               const ksys::evt::OrderParam* param) {
    if (!actor || !param)
        return;

    if (!ksys::act::hasTag(actor, ksys::act::tags::CookResult))
        return;

    void* item = nullptr;
    if (!param->getArrayByName("CookActorInfo", &item, nullptr))
        return;

    if (actor->checkDerivedRuntimeTypeInfo(uking::act::CookResult::getRuntimeTypeInfoStatic()))
        static_cast<uking::act::CookResult*>(actor)->setCookItem(item);
}

bool EventMgr::requestCreatePlayerShieldForEvent(const sead::SafeString& name) {
    if (name == sDefaultEquipment.left) {
        if (auto* info = uking::act::PlayerInfo::instance()) {
            if (auto* player = info->getPlayer())
                player->switchEquipment(name, 30);
        }
        return false;
    }

    if (name.isEmpty())
        return false;

    if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
        mgr->requestCreateArmor(name, -1, sead::SafeString::cEmptyString);
        return true;
    }
    return false;
}

// NON_MATCHING: the compiler assigns the temporaries to different registers and schedules the
// SafeString constructions differently; the sequence is equivalent.
bool EventMgr::requestCreatePlayerWeaponForEvent(const sead::SafeString& name) {
    if (name == sDefaultEquipment.right) {
        if (auto* info = uking::act::PlayerInfo::instance()) {
            if (auto* player = info->getPlayer())
                player->switchEquipment(name, 30);
        }
        return false;
    }

    if (name == sDefaultEquipment.bow) {
        if (auto* info = uking::act::PlayerInfo::instance()) {
            if (auto* player = info->getPlayer())
                player->switchEquipment(name, 30);
        }
        return false;
    }

    if (name.isEmpty())
        return false;

    if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
        mgr->requestCreateWeapon(name, 1, nullptr, sead::SafeString::cEmptyString);
        return true;
    }
    return false;
}

// NON_MATCHING: the compiler assigns the temporaries to different registers and schedules the
// SafeString constructions differently; the sequence is equivalent.
bool EventMgr::requestCreatePlayerEquipmentForEvent(const ksys::evt::OrderParam* param) {
    sead::SafeString armor_head = getPlayerEquipmentNameToChange(param, "ArmorHead");
    sead::SafeString armor_lower = getPlayerEquipmentNameToChange(param, "ArmorLower");
    sead::SafeString armor_upper = getPlayerEquipmentNameToChange(param, "ArmorUpper");
    sead::SafeString bow = getPlayerEquipmentNameToChange(param, "Bow");
    sead::SafeString shield = getPlayerEquipmentNameToChange(param, "Shield");
    sead::SafeString weapon = getPlayerEquipmentNameToChange(param, "Weapon");

    bool created = false;

    if (!armor_head.isEmpty()) {
        if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
            mgr->requestCreateArmor(armor_head, -1, sead::SafeString::cEmptyString);
            created = true;
        }
    }

    if (!armor_upper.isEmpty()) {
        if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
            mgr->requestCreateArmor(armor_upper, -1, sead::SafeString::cEmptyString);
            created = true;
        }
    }

    if (!armor_lower.isEmpty()) {
        if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
            mgr->requestCreateArmor(armor_lower, -1, sead::SafeString::cEmptyString);
            created = true;
        }
    }

    created |= requestCreatePlayerShieldForEvent(shield);
    created |= requestCreatePlayerWeaponForEvent(bow);
    created |= requestCreatePlayerWeaponForEvent(weapon);

    applyDisableSheikPadParam(param);

    return created;
}

// NON_MATCHING: the compiler reloads the EventMgr this pointer as the unused first argument of
// getPlayerEquipmentNameToChange instead of leaving the player pointer in place; the sequence is
// otherwise equivalent.
bool EventMgr::equipCreatedPlayerEquipmentForEvent(const ksys::evt::OrderParam* param) {
    auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance();
    if (!mgr)
        return false;

    if (!mgr->areAllWeaponActorsReady())
        return true;

    auto* info = uking::act::PlayerInfo::instance();
    if (!info)
        return false;

    auto* player = info->getPlayer();
    if (!player)
        return false;

    sead::SafeString armor_head = getPlayerEquipmentNameToChange(param, "ArmorHead");
    sead::SafeString armor_lower = getPlayerEquipmentNameToChange(param, "ArmorLower");
    sead::SafeString armor_upper = getPlayerEquipmentNameToChange(param, "ArmorUpper");
    sead::SafeString bow = getPlayerEquipmentNameToChange(param, "Bow");
    sead::SafeString shield = getPlayerEquipmentNameToChange(param, "Shield");
    sead::SafeString weapon = getPlayerEquipmentNameToChange(param, "Weapon");

    if (!armor_head.isEmpty())
        player->switchEquipmentForEvent(armor_head, -1);
    if (!armor_lower.isEmpty())
        player->switchEquipmentForEvent(armor_lower, -1);
    if (!armor_upper.isEmpty())
        player->switchEquipmentForEvent(armor_upper, -1);
    if (!bow.isEmpty())
        player->switchEquipmentForEvent(bow, -1);
    if (!shield.isEmpty())
        player->switchEquipmentForEvent(shield, -1);
    if (!weapon.isEmpty())
        player->switchEquipmentForEvent(weapon, -1);

    return false;
}

}  // namespace uking::event
