#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Sound/sndBgmArg.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class BgmFadeSLinkUser;

// FIXME: incomplete. Only the members needed to construct SilenceBgm are modelled.
class Bgm {
public:
    SEAD_RTTI_BASE(Bgm)
    Bgm() = default;
    virtual ~Bgm() = default;

protected:
    bool _8;    // 0x08
    u32 mType;  // 0x0c

public:
    BgmFadeSLinkUser* mBgmSilencer;  // 0x10

protected:
    BgmFadeSLinkUser* mBgmSilencerS;  // 0x18
    bool _20;                         // 0x20
    gdt::FlagHandle mFlagHandle;      // 0x24
};
KSYS_CHECK_SIZE_NX150(Bgm, 0x28);

/// A Bgm that is tracked by the Bgm priority list.
class PrioritizedBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(PrioritizedBgm, Bgm)

    u8 _28[0x14];  // 0x28

    // 0x3c: set to true when the occlusion level is at its maximum.
    bool mOccluded;
};
KSYS_CHECK_SIZE_NX150(PrioritizedBgm, 0x40);

/// Bgm that silences other music while special (e.g. "animal master") music plays.
class SilenceBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(SilenceBgm, Bgm)

    explicit SilenceBgm(const BgmArg& arg);

private:
    void init(const BgmArg& arg);
};

// The remaining Bgm kinds have not been decompiled yet; only their size and constructor are
// modelled here. The `_28` byte arrays stand in for the still unknown members.
#define KSYS_SND_DEFINE_BGM(NAME, PAD)                                                             \
    class NAME : public Bgm {                                                                      \
    public:                                                                                        \
        SEAD_RTTI_OVERRIDE(NAME, Bgm)                                                              \
        explicit NAME(const BgmArg& arg);                                                          \
                                                                                                   \
    private:                                                                                       \
        u8 _28[PAD];                                                                               \
    }

KSYS_SND_DEFINE_BGM(EnvBgm, 0x18);
KSYS_SND_DEFINE_BGM(TemperatureBgm, 0x68);
KSYS_SND_DEFINE_BGM(HorseBgm, 0x1c8);
KSYS_SND_DEFINE_BGM(FieldBattleBgm, 0x250);
KSYS_SND_DEFINE_BGM(SpotBgmMgr, 0x60);
KSYS_SND_DEFINE_BGM(MazeForestBgm, 0x1b0);
KSYS_SND_DEFINE_BGM(BigMazeBgm, 0x1a8);
KSYS_SND_DEFINE_BGM(AnimalMasterBgm, 0x1a8);
KSYS_SND_DEFINE_BGM(BloodyMoonBgm, 0x10);
KSYS_SND_DEFINE_BGM(CastleBgm, 0x1e8);
KSYS_SND_DEFINE_BGM(SandwormBgm, 0x1d8);
KSYS_SND_DEFINE_BGM(AssassinSeniorBgm, 0x198);
KSYS_SND_DEFINE_BGM(DragonBgm, 0x40);
KSYS_SND_DEFINE_BGM(GuardianBgm, 0x218);
KSYS_SND_DEFINE_BGM(GuardianFixedBgm, 0x1d8);
KSYS_SND_DEFINE_BGM(DungeonBattleBgm, 0x1d0);
KSYS_SND_DEFINE_BGM(DungeonNormalBgm, 0x198);
KSYS_SND_DEFINE_BGM(DungeonRewardBgm, 0x190);
KSYS_SND_DEFINE_BGM(TutorialDungeonBattleBgm, 0x188);
KSYS_SND_DEFINE_BGM(RemainsNormalBgm, 0x1e8);
KSYS_SND_DEFINE_BGM(GanonGrudgeBattleBgm, 0x1b0);
KSYS_SND_DEFINE_BGM(CurseGanonBgm, 0x188);
KSYS_SND_DEFINE_BGM(GanonBgm, 0x178);
KSYS_SND_DEFINE_BGM(GanonBeastBgm, 0x190);
KSYS_SND_DEFINE_BGM(FinalTrialBossBattleBgm, 0x268);
KSYS_SND_DEFINE_BGM(OneHitKillTrialBgm, 0x268);

#undef KSYS_SND_DEFINE_BGM

/// Shared by the Golem and Giant BGMs, which only differ in their BGM type name.
class GolemGiantBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(GolemGiantBgm, Bgm)

    GolemGiantBgm(const BgmArg& arg, const sead::SafeString& name);

private:
    u8 _28[0x1c0];
};

/// Adds the fade-state node to the Bgm priority list (0x710101d970).
void addBgmToPriorityList(BgmFadeSLinkUser** node);

/// Creates the Bgm described by @p arg, or returns nullptr for an unknown type.
/// 0x7100ff6e2c
Bgm* allocBgm(const BgmArg& arg);

/// 0x7100ffdc80: returns the currently playing Bgm, if any.
PrioritizedBgm* getBgm();

/// Base class of event BGMs. FIXME: only the members needed by other decompiled code are
/// modelled.
class EventBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(EventBgm, Bgm)
    explicit EventBgm(const BgmArg& arg);

private:
    u8 _28[0x1c0];  // 0x28
};

/// Base class of the "Remains" event battle BGMs.
class EventBgmRemainsBattleBase : public EventBgm {
public:
    SEAD_RTTI_OVERRIDE(EventBgmRemainsBattleBase, EventBgm)

    /// Set while the weather tag requests the RemainsElectric battle music.
    bool mIsElecBattle;  // 0x1e8
};

class EventBgmRemainsElecBattle : public EventBgmRemainsBattleBase {
public:
    SEAD_RTTI_OVERRIDE(EventBgmRemainsElecBattle, EventBgmRemainsBattleBase)
};

/// Returns the currently playing "RemainsElecBattleBgm", if it is playing.
/// 0x7100ffe2d0
EventBgmRemainsElecBattle* getRemainsElecBattleBgmMaybe();

}  // namespace ksys::snd
