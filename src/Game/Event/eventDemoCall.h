#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}

namespace ksys::evt {
class BaseProcLinkForEvent;
}

namespace uking::act {
class Player;
}

namespace uking {
struct CookItem;
}

namespace uking::event {

/// Returns the "CurrentActorName" event parameter name.
const sead::SafeString& getStr_CurrentActorName();

/// Returns the "SharpWeaponAddValue" event parameter name.
const sead::SafeString& getStr_SharpWeaponAddValue();

/// Returns the "SharpWeaponAddType" event parameter name.
const sead::SafeString& getStr_SharpWeaponAddType();

/// Returns whether the event that @a link belongs to is Demo000_0 or Demo002_0.
bool isDemo000Or002(const ksys::evt::BaseProcLinkForEvent* link);

/// Returns whether Demo006_0 (the game over demo) is the currently active event.
bool isEventDemo006_0Active();

/// Returns whether the currently active event is Demo000_0, Demo001_0 or Demo002_0.
bool isActiveEventDemo000Or001Or002();

/// Returns whether the active event requests that non-demo members are paused.
bool isActiveEventPauseNonDemoMembers();

/// Returns whether the active event is playing.
bool isActiveEventPlaying();

/// Returns whether the active event's flow is a movie.
bool isActiveEventMovie();

/// Returns whether the active event uses the timeline flow.
bool eventMgrIsActiveEventTimeline();

/// Returns false. Its purpose is unclear; it is only called by GameScene::genStage.
bool returnFalse(ksys::act::Actor* actor);

/// Asks the event manager to start the event @a event_name at its entry point @a entry_point on
/// behalf of @a actor. The arguments are not used when the actor is null.
bool callEvent(ksys::act::Actor* actor, const sead::SafeString& event_name,
               const sead::SafeString& entry_point, bool is_async, bool force_start);

/// Same as above, but also sets the transform that the event starts at.
bool callEvent(ksys::act::Actor* actor, const sead::SafeString& event_name,
               const sead::SafeString& entry_point, const sead::Matrix34f& transform, bool is_async,
               bool force_start);

/// Starts the scene start event @a event_name at its entry point @a entry_point, positioned at
/// @a transform.
bool callSceneStartDemo(const sead::SafeString& event_name, const sead::SafeString& entry_point,
                        const sead::Matrix34f& transform, bool is_async, bool force_start);

/// Starts the scene start demo (Demo008_2 on dungeon maps, Demo025_0 otherwise) at @a transform.
bool callSceneStartDemoAuto(const sead::Matrix34f& transform, bool force_start);

/// Starts the game over demo for @a player.
bool callPlayerGameOverDemo(uking::act::Player* player);

/// Starts the respawn event for @a player (Demo048_1 while the Water Relic battle is pending,
/// Demo048_0 otherwise).
bool callPlayerRespawnEvent(uking::act::Player* player);

/// Starts the controls demo Demo049_0 at its entry point @a entry_point for the player.
bool callDemo049_controlsDemo(const sead::SafeString& entry_point);

/// Starts the Demo025_1 demo shown when exiting the E3 demo.
bool callDemo025_1_E3Exit();

/// Starts the cooking demo event ("Demo001_0") for @a actor.
bool callCookingDemo(ksys::act::Actor* actor, CookItem* cook_item, CookItem* cook_result);

/// Starts the warp demo Demo005_0 for @a actor, storing the warp destination in the event's order
/// parameters.
bool callDemo005_0(ksys::act::Actor* actor, const sead::SafeString& warp_dest_map_name,
                   const sead::SafeString& warp_dest_pos_name);

/// Starts the warp demo Demo616_0 for @a actor, storing the warp destination in the event's order
/// parameters.
bool callDemo616_0(ksys::act::Actor* actor, const sead::SafeString& warp_dest_map_name,
                   const sead::SafeString& warp_dest_pos_name);

/// Starts the Demo007_1 event asynchronously for @a actor.
bool callDemo007_1(ksys::act::Actor* actor);

}  // namespace uking::event
