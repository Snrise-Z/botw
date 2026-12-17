#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// Base class shared by the NPC actors.
/// TODO: only the parts needed by the decompiled NPC code are modelled so far. The members
/// belonging to NPCBase itself are still opaque.
class NPCBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(NPCBase, ksys::act::Actor)
public:
    explicit NPCBase(const ksys::act::BaseProc::CreateArg& arg);
    ~NPCBase() override;

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;

private:
    // NPCBase's own members are not decompiled yet.
    /* 0x83c */ u8 _83c[0x7d];

public:
    /// Set while the NPC is at the rain anchor it walked to.
    /* 0x8b9 */ u8 mIsAtRainAnchor;

private:
    /* 0x8ba */ u8 _8ba[0x1b6];

public:
    /// Path of the AI action the NPC is currently running, as cached by the game.
    /* 0xa70 */ sead::SafeString mCurrentActionPath;

private:
    /* 0xa80 */ u8 _a80[0x48];

public:
    /// The NPC's current schedule anchor, stored as "<schedule>:<anchor>". Set by the
    /// ChangeScheduleAnchor action so the schedule system knows where the NPC should go.
    /* 0xac8 */ sead::FixedSafeString<32> mScheduleAnchorName;

private:
    /* 0xb00 */ u8 _b00[0xc18 - 0xb00];

public:
    /// AS name the NPC plays while it looks at the player; empty means the default one ("Wait").
    /* 0xc18 */ sead::FixedSafeString<64> mWaitASName;

private:
    /* 0xc70 */ u8 _c70[4];

public:
    /// The NPC's current terror level.
    /* 0xc74 */ s32 mTerrorLevel;
};
KSYS_CHECK_SIZE_NX150(NPCBase, 0xc78);

}  // namespace uking::act
