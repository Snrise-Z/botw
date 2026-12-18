#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "container/seadRingBuffer.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

class PlayerBase;

class PlayerInfoBase {
public:
    PlayerInfoBase();
    virtual ~PlayerInfoBase();
};

class PlayerInfo : public PlayerInfoBase {
    // NON_MATCHING: codegen only; the note for uking::query::IsEquippedWithLowerBody::doQuery is
    // duplicated here because this inlined accessor is the first code that function emits, so the
    // mismatch-comment checker looks for it around this line.
    SEAD_SINGLETON_DISPOSER(PlayerInfo)
    PlayerInfo();
    ~PlayerInfo() override;

public:
    ksys::act::BaseProcLink& getPlayerLink() { return mPlayerLink; }
    ksys::act::BaseProcLink& getHorseLink() { return mHorseLink; }
    bool init();
    void setPlayerActor(PlayerBase* player);
    void resetPlayer(PlayerBase* player);
    bool acquireHorse(ksys::act::BaseProc* horse);
    void setHorseLink(const ksys::act::BaseProcLink& horse_link);
    PlayerBase* getPlayer() const;
    PlayerBase* getPlayer_() const;                // possibly duped by compiler?
    ksys::act::Actor* getRiddenHorse() const;      // requires PlayerBase vtable
    void setMaxLifeForPlayerActor(s32 max_heart);  // requires PlayerBase
    s32 getMaxLifeFromPlayerActor() const;
    void setMaxHeartValue(s32 quarter_hearts);
    u32 getMaxHeartValue() const;
    void updateMaxHeartValueFromGameData();
    void setLifeForPlayerActor(s32 life);
    s32 getLifeFromPlayerActor() const;
    void updateCurrentHartFlagFromPlayerActor();  // TODO
    void updateLifeAfterGameOver();               // requires a global flag
    void
    resetLifeToBeforeSwordPull();     // requires HeartDisplayMgr (0x25D6578) and PlayerBase vtable
    void saveLifeInfoForSwordPull();  // requires PlayerBase vtable
    void recoverLife();
    void setStaminaCurrentMax(f32 max_stamina);
    f32 getStaminaCurrentMax() const;
    void updateStaminaCurrentMaxFromGameData();
    void setStaminaMax(f32 max_stamina);
    f32 getStaminaMax() const;
    void updateStaminaMaxFromGameData();
    void setMaxStaminaForPlayerActor(f32 max_stamina);  // requires PlayerBase
    f32 getMaxStamina() const;                          // requires PlayerBase
    void recoverStamina();                              // requires PlayerBase
    void recoverCondition();                            // requires PlayerBase

    PlayerBase* getPlayerUnchecked();

    /// Returns the player actor's proc link, or the dummy link if there is no player.
    static ksys::act::BaseProcLink& getSomeProcLink();

    /// Acquires the player actor into the accessor. Returns whether a player was acquired.
    static bool getPlayerMaybe(ksys::act::ActorLinkConstDataAccess* accessor);

    sead::Vector3f& getPlayerPos();
    sead::Vector3f& getPlayerPosForPostCalc();

    /// Returns the player actor's eighth position copy (PlayerBase::getPosCopy8).
    sead::Vector3f& getPlayerPosCopy8();

private:
    // These are probably debug stuff that were removed
    class Info1 : public PlayerInfoBase {
    public:
        Info1();
        ~Info1() override;
    } mInfo1;
    class Info2 : public PlayerInfoBase {
    public:
        Info2();
        ~Info2() override;
    } mInfo2;
    class Info3 : public PlayerInfoBase {
    public:
        Info3();
        ~Info3() override;
    } mInfo3;
    class Info4 : public PlayerInfoBase {
    public:
        Info4();
        ~Info4() override;
    } mInfo4;
    class Info5 : public PlayerInfoBase {
    public:
        Info5();
        ~Info5() override;
    } mInfo5;
    class Info6 : public PlayerInfoBase {
    public:
        Info6();
        ~Info6() override;
    } mInfo6;
    class Info7 : public PlayerInfoBase {
    public:
        Info7();
        ~Info7() override;
    } mInfo7;

public:
    // Read directly by uking::action::DemoApplyDamageForPlayer::oneShot_.
    PlayerBase* mPlayerActor = nullptr;

private:
    ksys::act::BaseProcLink mPlayerLink;
    ksys::act::BaseProcLink mHorseLink;
    sead::Vector3f mPlayerPos{0, 0, 0};
    sead::Vector3f mPlayerPosForPostCalc{0, 0, 0};
    f32 mMaxHeartValue = 0;
    f32 mStaminaCurrentMax = 1000;  // 1000 = 1 wheel
    f32 mStaminaMax = 1000;
    f32 mLifeBeforeSwordPull = 0;
    f32 mExtraLifeBeforeSwordPull = 0;
    sead::FixedRingBuffer<sead::Vector3f, 60> mPreviousPositions;
    f32 _3a0 = 65535;
    f32 _3a4 = 65535;
    f32 _3a8 = -1;
};
KSYS_CHECK_SIZE_NX150(PlayerInfo, 0x3B0);

/// Returns the player actor's position, or the zero vector if there is no player.
sead::Vector3f& getPlayerPosition();

/// Returns true if the player actor exists.
bool hasPlayerProc();

/// Acquires the player actor into `accessor`.
void acquirePlayerActor_0(ksys::act::ActorLinkConstDataAccess* accessor);

/// Starts the stamina gauge-up demo.
/// The body (0x710073bb28) has not been decompiled yet; only its signature is known.
void startStaminaGaugeUpDemo(bool is_increase, bool is_move_center);

/// Returns whether the stamina gauge-up demo has finished.
/// The body (0x710073bb54) has not been decompiled yet; only its signature is known.
bool isGaugeUpDemoFinishedMaybe();

/// Returns the player actor from the player info singleton, or null if there is none.
PlayerBase* getPlayerActorFromInfo();

}  // namespace uking::act

namespace uking {
/// Set while the stage is being restarted after a game over.
extern bool sIsRestartStageFromGameOver;
}  // namespace uking
