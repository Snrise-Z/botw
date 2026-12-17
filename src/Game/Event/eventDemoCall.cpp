#include "Game/Event/eventDemoCall.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Event/EventMgr.h"
#include "Game/Event/GameEventSystem.h"
#include "Game/GameConfig.h"
#include "Game/Scene/gameScene.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Event/evtOrderParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/Vibration.h"

namespace uking::event {

namespace {

sead::SafeString sStrCurrentActorName = "CurrentActorName";
sead::SafeString sStrSharpWeaponAddValue = "SharpWeaponAddValue";
sead::SafeString sStrSharpWeaponAddType = "SharpWeaponAddType";

}  // namespace

const sead::SafeString& getStr_CurrentActorName() {
    return sStrCurrentActorName;
}

const sead::SafeString& getStr_SharpWeaponAddValue() {
    return sStrSharpWeaponAddValue;
}

const sead::SafeString& getStr_SharpWeaponAddType() {
    return sStrSharpWeaponAddType;
}

bool eventMgrHasActiveEvent() {
    return ksys::evt::Manager::instance()->hasActiveEvent();
}

bool isDemo000Or002(const ksys::evt::BaseProcLinkForEvent* link) {
    const sead::SafeString name(link->getMetadata().getEventName().cstr());
    return name == "Demo000_0" || name == "Demo002_0";
}

bool isEventDemo006_0Active() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    return manager->isActiveEventNameEqualTo("Demo006_0", "");
}

bool isActiveEventDemo000Or001Or002() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    return manager->isActiveEventNameEqualTo("Demo000_0", "") ||
           manager->isActiveEventNameEqualTo("Demo001_0", "") ||
           manager->isActiveEventNameEqualTo("Demo002_0", "");
}

bool callSceneStartDemo(const sead::SafeString& event_name, const sead::SafeString& entry_point,
                        const sead::Matrix34f& transform, bool is_async, bool force_start) {
    return callEvent(nullptr, event_name, entry_point, transform, is_async, force_start);
}

bool callSceneStartDemoAuto(const sead::Matrix34f& transform, bool force_start) {
    bool start_demo_008_2 = false;
    if (uking::StageInfo::getCurrentMapType() == "CDungeon" ||
        uking::StageInfo::getCurrentMapType() == "MarioClubTestDungeon") {
        if (!uking::GameScene::isOpenWorldDemo()) {
            start_demo_008_2 = true;
        } else if (auto* config = uking::GameConfig::instance()) {
            start_demo_008_2 = config->isOutsideDungeon();
        }
    }

    if (start_demo_008_2)
        return callEvent(nullptr, "Demo008_2", "Demo008_2", transform, true, force_start);

    return callEvent(nullptr, "Demo025_0", "Demo025_0", transform, false, force_start);
}

bool callPlayerGameOverDemo(uking::act::Player* player) {
    sead::SafeString event_name("Demo006_0");
    sead::SafeString entry_point("Demo006_0");
    if (!player)
        return false;

    return callEvent(nullptr, event_name, entry_point, player->getMtx(), true, false);
}

bool callPlayerRespawnEvent(uking::act::Player* player) {
    sead::FixedSafeString<16> event_name("Demo048_0");
    sead::FixedSafeString<16> entry_point("Demo048_0");
    if (!player)
        return false;

    if (ksys::gdt::getFlag_Water_Relic_BattleTime()) {
        event_name = "Demo048_1";
        entry_point = "Demo048_1";
    }

    return callEvent(nullptr, event_name, entry_point, player->getMtx(), true, false);
}

bool callDemo049_controlsDemo(const sead::SafeString& entry_point) {
    sead::SafeString event_name("Demo049_0");
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    return callEvent(nullptr, event_name, entry_point, accessor.getActorMtx(), true, false);
}

bool callDemo025_1_E3Exit() {
    sead::SafeString event_name("Demo025_1");
    sead::SafeString entry_point("Demo025_1");
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    return callEvent(nullptr, event_name, entry_point, accessor.getActorMtx(), true, false);
}

bool callCookingDemo(ksys::act::Actor* actor, CookItem*, CookItem*) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    ksys::evt::Metadata metadata("Demo001_0", "Demo001_0", "");
    auto* order_param = metadata.getOrderParam();
    if (!order_param)
        return false;

    ksys::evt::CallArg arg;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    return manager->callEvent(&arg);
}

bool callDemo005_0(ksys::act::Actor* actor, const sead::SafeString& warp_dest_map_name,
                   const sead::SafeString& warp_dest_pos_name) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    ksys::evt::Metadata metadata("Demo005_0", "Demo005_0", "");
    auto* order_param = metadata.getOrderParam();
    if (!order_param)
        return false;

    if (!order_param->addParamString(warp_dest_map_name, "Arg_WarpDestMapName"))
        return false;

    if (!order_param->addParamString(warp_dest_pos_name, "Arg_WarpDestPosName"))
        return false;

    ksys::evt::CallArg arg;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    if (!manager->callEvent(&arg))
        return false;

    if (uking::StageInfo::getCurrentMapType() == "MainFieldDungeon" &&
        uking::StageInfo::getCurrentMapName() == "FinalTrial") {
        ksys::Vibration::instance()->stop();
    }

    return true;
}

bool callDemo616_0(ksys::act::Actor* actor, const sead::SafeString& warp_dest_map_name,
                   const sead::SafeString& warp_dest_pos_name) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    ksys::evt::Metadata metadata("Demo616_0", "Demo616_0", "");
    auto* order_param = metadata.getOrderParam();
    if (!order_param)
        return false;

    if (!order_param->addParamString(warp_dest_map_name, "Arg_WarpDestMapName"))
        return false;

    if (!order_param->addParamString(warp_dest_pos_name, "Arg_WarpDestPosName"))
        return false;

    ksys::evt::CallArg arg;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    return manager->callEvent(&arg);
}

bool returnFalse(ksys::act::Actor*) {
    return false;
}

// NON_MATCHING: the compiler stores the CallArg metadata/user-data pair and the async flag in a
// different order; the logic is identical.
bool callDemo007_1(ksys::act::Actor* actor) {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    ksys::evt::Metadata metadata("Demo007_1", "Demo007_1", "");
    metadata.setSkipIsStartableAirCheck(false);
    metadata.setForceStart(false);

    ksys::evt::CallArg arg;
    arg.mIsAsync = true;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    return manager->callEvent(&arg);
}

bool isActiveEventPlaying() {
    auto* event = ksys::evt::Manager::instance()->getActiveEventForEventSystem();
    if (!event)
        return false;

    return event->isPlaying();
}

bool isActiveEventPauseNonDemoMembers() {
    auto* event = ksys::evt::Manager::instance()->getActiveEventForEventSystem();
    if (!event)
        return false;

    return event->byte3FlagIsSet();
}

bool eventMgrIsActiveEventTimeline() {
    return ksys::evt::Manager::instance()->isActiveEventTimeline();
}

bool isActiveEventMovie() {
    auto* event = ksys::evt::Manager::instance()->getActiveEventForEventSystem();
    if (!event)
        return false;

    // Movie events have flow type 2.
    return event->getEventFlowType() == 2;
}

const sead::SafeString& getActiveEventName() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager->hasActiveEvent())
        return sead::SafeString::cEmptyString;

    auto* event = manager->getActiveEventForEventSystem();
    return event ? static_cast<const sead::SafeString&>(event->getEventName()) :
                   sead::SafeString::cEmptyString;
}

}  // namespace uking::event
