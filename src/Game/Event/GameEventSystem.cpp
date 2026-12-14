#include "Game/Event/GameEventSystem.h"

#include <basis/seadNew.h>
#include <gfx/seadColor.h>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Event/EventMgr.h"
#include "Game/Event/eventAction.h"
#include "Game/Event/eventActor.h"
#include "Game/Event/eventEventPlayerFlowchart.h"
#include "Game/Event/eventEventPlayerMovie.h"
#include "Game/Event/eventMovieDemoState.h"
#include "Game/Scene/SceneMgr.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Event/evtQuery.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/Rumble.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiFade.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace uking::event {

ksys::evt::MovieDemoStateBase* GameEventSystem::makeMovieDemoState(sead::Heap* heap) {
    return new (heap, alignof(MovieDemoState)) MovieDemoState();
}

ksys::evt::EventFlowControl* GameEventSystem::makeEventPlayer(const ksys::evt::Event::InitArg& arg,
                                                              ksys::evt::Event* event) {
    if (arg.mMovie != nullptr || arg.mTextOnlyMovie) {
        return new (arg.mHeap, alignof(EventPlayerMovie)) EventPlayerMovie(arg.mHeap, event);
    }

    return new (arg.mHeap, alignof(EventPlayerFlowchart)) EventPlayerFlowchart(arg.mHeap, event);
}

ksys::evt::Actor* GameEventSystem::makeActor(const ksys::evt::ActorBinding* binding,
                                             ksys::evt::ActorManager* manager, sead::Heap* heap) {
    return new (heap, alignof(Actor)) Actor(binding, manager, heap);
}

ksys::evt::ActionBase* GameEventSystem::makeAction(const evfl::ResAction* action,
                                                   ksys::evt::ActorBase* parent, sead::Heap* heap) {
    return new (heap, alignof(Action)) Action(action, parent);
}

ksys::evt::Query* GameEventSystem::makeQuery(const evfl::ResQuery* query,
                                             ksys::evt::ActorBase* parent, sead::Heap* heap) {
    return new (heap, alignof(ksys::evt::Query)) ksys::evt::Query(query, parent);
}

// NON_MATCHING: the compiler materialises the boolean result in one register and converts it at
// the single exit instead of branching to separate return blocks; the logic is identical.
bool GameEventSystem::canStartEventEvenInAir(ksys::evt::BaseProcLinkForEvent* link) {
    const ksys::evt::Metadata& metadata = link->getMetadata();
    const char* event_name = metadata.getEventName().cstr();
    if (event_name[0] == sead::SafeString::cNullChar)
        return false;

    const char* entry_point_name = metadata.getEntryPointName().cstr();

    if (sead::SafeString(event_name) == "SDemo_E-6") {
        if (sead::SafeString(entry_point_name) == "FirstTouchdown") {
            auto* player_info = uking::act::PlayerInfo::instance();
            if (!player_info)
                return false;

            auto* player = player_info->getPlayer();
            if (!player)
                return false;

            return player->mIsInAir & 1;
        }
    }

    if (sead::SafeString(event_name) == "Demo018_0") {
        if (sead::SafeString(entry_point_name) == "Demo018_0")
            return !ksys::gdt::getBoolByKey("Wind_Relic_Rescued", false);
    }

    return true;
}

bool GameEventSystem::getMapStartPosMtx(sead::Matrix34f* mtx, const sead::SafeString& stage_name,
                                        const sead::SafeString& pos_name) {
    SceneMgr::instance()->setStageName(stage_name);

    sead::Vector3f map_pos[2];
    const bool result = SceneMgr::instance()->getMapPosition(
        pos_name, map_pos, SceneMgr::instance()->getStageName(), nullptr);
    if (result) {
        const sead::Vector3f rotation = map_pos[1] * (1.0f / 180.0f) * sead::Mathf::pi();
        mtx->makeRT(rotation, map_pos[0]);
    }

    return result;
}

void GameEventSystem::startOrStopRumble(s32 pattern, s32 length) {
    auto* rumble = ksys::Rumble::instance();
    if (!rumble)
        return;

    if (pattern < 0)
        rumble->stop();
    else
        rumble->start(static_cast<u32>(pattern), length);
}

void GameEventSystem::calcEventSystemAndFadeColor() {
    EventMgr::instance()->calc();

    auto* fade_demo =
        sead::DynamicCast<ksys::ui::ScreenFadeDemo>(eui::ScreenMgr::instance()->getScreen(0x45));
    auto* fade = sead::DynamicCast<ksys::ui::Fade>(eui::ScreenMgr::instance()->getScreen(0x4e));

    if ((fade_demo && (fade_demo->isOpened() || fade_demo->isOpening()) &&
         fade_demo->isColorAnimatorFinished() == 1) ||
        (fade && (fade->isOpened() || fade->isOpening()) && fade->isColorAnimatorFinished() == 1)) {
        ksys::ui::setFadeColor(sead::Color4f::cBlack);
    } else {
        ksys::ui::setFadeColor(sead::Color4f::cWhite);
    }
}

}  // namespace uking::event
