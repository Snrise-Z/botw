#include "Game/Event/EventMgr.h"

#include <basis/seadNew.h>
#include <evfl/ResActor.h>
#include <ore/ResMetaData.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actCookResult.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Event/GameEventSystem.h"
#include "Game/PauseCtrl.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtOrderParam.h"
#include "KingSystem/Game/gameEventSystem.h"
#include "KingSystem/System/ControllerEnableMgr.h"
#include "KingSystem/System/ControllerEnableRequester.h"
#include "KingSystem/System/DebugBoardTransceiverRef.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/ksys.h"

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

// NON_MATCHING: the compiler schedules the singleton disposer store after the primary vtable load
// instead of before it; the instruction sequence is otherwise identical.
SEAD_SINGLETON_DISPOSER_IMPL(EventMgr)

EventMgr::EventMgr() : mTransceiver(*this) {}

// EventMgr::~EventMgr() is defined in gameSpeakerInfo.cpp so that the compiler can inline
// SpeakerInfo's destructor, matching the original.

// NON_MATCHING: the compiler schedules the transceiver store and the debug board registration
// temporary differently; the sequence is equivalent.
void EventMgr::init(sead::Heap* heap) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return;

    mTxOnly =
        new (heap, alignof(ksys::MessageTransceiverTxOnly)) ksys::MessageTransceiverTxOnly(this);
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
            if (mControllerRequestDisableState[index])
                requester->setRequestState(1, false);
            else
                requester->setRequestState(1, true);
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
bool EventMgr::requestCreatePlayerEquipmentForEvent(const evfl::ResActor* param) {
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
bool EventMgr::equipCreatedPlayerEquipmentForEvent(const evfl::ResActor* param) {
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

int EventMgr::handleMessage(const ksys::Message& message) {
    return true;
}

// NON_MATCHING: after the speaker is set the compiler merges the final actor state checks into
// the fallthrough return because both yield false; the instruction sequence is otherwise
// equivalent.
bool EventMgr::setSpeaker(ksys::act::Actor* actor) {
    if (!actor)
        return false;

    if (actor->getName() == "NPC_DRCVoice")
        return false;

    if (actor->getName() == "NPC_GodVoice")
        return false;

    if (mSpeakerInfo.setSpeaker(actor))
        return true;

    if (actor->isDelete())
        return false;

    return false;
}

void EventMgr::resetSpeaker() {
    mSpeakerInfo.reset();
}

void EventMgr::acquireSpeakerActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor)
        mSpeakerInfo.acquireActor(accessor);
}

// NON_MATCHING: the compiler keeps the EventMgr pointer in a different callee-saved register,
// shifting the prologue and epilogue; the sequence is otherwise equivalent.
void EventMgr::setEventResourceLoading(s32 loading) {
    mEventResourceLoading = loading;
    uking::PauseCtrl::instance()->setFlag(3, loading != 0);
    if (mEventResourceLoading)
        _13c = 0;

    if (ksys::evt::Manager::instance()->getFlags() & 0x80)
        return;

    ksys::ui::showLoadSaveIcon(loading != 0 && ksys::getSceneStatus() != 4);
}

void EventMgr::setMoviePlayingFlag(bool playing) {
    uking::PauseCtrl::instance()->setFlag(5, playing);
}

bool isActiveEventByte3FlagSet() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    auto* event = manager->getActiveEventForEventSystem();
    if (!event)
        return false;

    return event->byte3FlagIsSet();
}

void EventMgr::unregisterEvent(ksys::evt::Event* event) {
    auto* link = event->getBaseProcLink();
    if (link->getMetadata().getFlags().getDirect() == 500) {
        const u64 flags = event->getFlagsDirect();
        if (flags & 0x400000)
            --mDisableControllerEventCount;
        else if (flags & 0x800000)
            --mEnableControllerEventCount;
        else
            return;
    } else {
        --mNestingLevel;
    }

    mEventNestingControlState = true;
}

// NON_MATCHING: the compiler hoists the event flags load above the byte3 flag query and assigns
// the temporaries to different registers; the sequence is otherwise equivalent.
void EventMgr::registerEvent(ksys::evt::Event* event) {
    auto* link = event->getBaseProcLink();
    if (link->getMetadata().getFlags().getDirect() == 500) {
        const u64 flags = event->getFlagsDirect();
        if (flags & 0x400000)
            ++mDisableControllerEventCount;
        else if (flags & 0x800000)
            ++mEnableControllerEventCount;
        else
            return;

        mEventNestingControlState = true;
        return;
    }

    const s32 nesting = mNestingLevel + 1;
    if (mNestingLevel >= 8) {
        mNestingLevel = nesting;
        return;
    }

    const u64 flags = event->getFlagsDirect();
    const bool byte3 = event->byte3FlagIsSet();
    bool request_disable;
    if (flags & 0x400000)
        request_disable = true;
    else
        request_disable = !(flags & 0x800000) && !byte3;

    const s32 idx = nesting < 9 ? nesting : 0;
    mControllerRequestDisableState[idx] = request_disable;
    mControllerEnabledState[idx] = !event->byte3FlagIsSet();
    mNestingLevel = nesting;
    mEventNestingControlState = true;
}

// NON_MATCHING: the compiler schedules the temporary SafeStrings and register assignments
// differently and tracks the found parameter string without its stored length; the sequence is
// otherwise equivalent.
const char* EventMgr::getPlayerEquipmentNameToChange(const evfl::ResActor* param,
                                                     const sead::SafeString& name) {
    const ore::ResMetaData* params = param->params.Get();
    if (!params)
        return sead::SafeString::cEmptyString.cstr();

    const char* value = nullptr;
    if (const auto* meta = params->Get(name.cstr(), ore::ResMetaData::DataType::kString)) {
        if (const auto* str = meta->value.str.Get())
            value = str->data();
    }

    sead::FixedSafeString<32> disable_name;
    disable_name.format("Disable%s", name.cstr());
    const auto* disable_meta = params->Get(disable_name.cstr(), ore::ResMetaData::DataType::kBool);
    if (disable_meta && disable_meta->value.i != 0) {
        if (name == "Bow")
            value = sDefaultEquipment.bow.cstr();
        else if (name == "Shield")
            value = sDefaultEquipment.left.cstr();
        else if (name == "Weapon")
            value = sDefaultEquipment.right.cstr();
    }

    auto* manager = ksys::evt::Manager::instance();
    if (manager) {
        if (auto* link = manager->getPlayerLink()) {
            sead::FixedSafeString<64> default_name;
            if (name == "ArmorHead")
                link->getArmorNameOrDefault(0, &default_name);
            else if (name == "ArmorLower")
                link->getArmorNameOrDefault(2, &default_name);
            else if (name == "ArmorUpper")
                link->getArmorNameOrDefault(1, &default_name);
            else if (name == "Bow")
                link->getBowNameOrDefault(&default_name);
            else if (name == "Shield")
                link->getShieldNameOrDefault(&default_name);
            else if (name == "Weapon")
                link->getSwordNameOrDefault(&default_name);

            if (value && default_name == value)
                return sead::SafeString::cEmptyString.cstr();
        }
    }

    return value ? value : sead::SafeString::cEmptyString.cstr();
}

}  // namespace uking::event
