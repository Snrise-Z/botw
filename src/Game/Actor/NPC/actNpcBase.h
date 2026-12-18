#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::act {

/// Base class of the NPC actors. It holds the schedule, talk and quest trigger state that is
/// shared by all NPCs, and sets up the NPC's physics and animation for the calc phase.
class NPCBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(NPCBase, ksys::act::Actor)
public:
    explicit NPCBase(const ksys::act::BaseProc::CreateArg& arg);
    ~NPCBase() override;

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;

    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void reloadPlacementParamsForDebug() override;

    /// Copies @a event_name, @a entry_point and @a type into the NPC's quest trigger event
    /// fields, truncating them to the fields' capacities.
    void setQuestTriggerEventStrings(const char* event_name, const char* entry_point,
                                     const char* type);

private:
    /* 0x840 */ u64 _840 = 0;

public:
    /// Moves the NPC along its rail (used by the NPC's rail move actions).
    /* 0x848 */ ksys::map::RailMover mRailMover;

private:
    /* 0x8a8 */ sead::SafeString _8a8;
    /* 0x8b8 */ u8 _8b8 = 0;

public:
    /// Read by IsArriveAnchorForRain::doQuery().
    /* 0x8b9 */ u8 mIsAtRainAnchor = 0;

    /// The event name, entry point name and event type of the NPC's quest trigger event, as
    /// stored by setQuestTriggerEventStrings().
    /* 0x8c0 */ sead::FixedSafeString<64> mQuestTriggerEventName;
    /* 0x918 */ sead::FixedSafeString<128> mQuestTriggerEntryPoint;
    /* 0x9b0 */ sead::FixedSafeString<16> mQuestTriggerType;
    /// Not yet identified.
    /* 0x9d8 */ sead::FixedSafeString<128> _9d8;

    /// The path of the NPC's current AI action. Read by the CheckActorAction queries and by
    /// IsArriveAnchorForRain::doQuery() and IsNeedEquipWeapon::doQuery().
    /* 0xa70 */ sead::FixedSafeString<64> mCurrentActionPath;

    /// The NPC's current schedule anchor, "<schedule>:<anchor>". Written by
    /// ChangeScheduleAnchor::oneShot_().
    /* 0xac8 */ sead::FixedSafeString<32> mScheduleAnchorName;

    /// The message id of the NPC's current talk action. Written by
    /// NPCTalkToPlayerAction::oneShot_(), which reads NPCTalkToPlayerAction's message id dynamic
    /// parameter.
    /* 0xb00 */ sead::FixedSafeString<256> mMessageId;

    /// The AS name of the NPC's current talk action. Written by
    /// NPCTalkToPlayerAction::oneShot_() and read by NPCTalkBalloon::enter_() as the AS name of
    /// its attention child.
    /* 0xc18 */ sead::FixedSafeString<64> mWaitASName;

    /// Not yet identified: set to 2 by NPCTalkToPlayerAction::oneShot_().
    /* 0xc70 */ u32 _c70 = 0;

    /// The NPC's current terror level. Read by CheckTerrorLevel::doQuery() and by the
    /// CheckActorAction queries.
    /* 0xc74 */ s32 mTerrorLevel = 0;
};
KSYS_CHECK_SIZE_NX150(NPCBase, 0xc78);

}  // namespace uking::act
