#pragma once

#include <container/seadBuffer.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// The last two slots are reserved for custom event requests.
/// SEAD stringifies these names, including the spaces around each comma.
// clang-format off
SEAD_ENUM(DuckerType,
          cSlowBgm , cSlowSe , cFocus , cSquat , cPauseIngame , cPauseEvent , cBattleEnv ,
          cGrudgeEnv , cGrudgeEnvBoost , cBloody , cBossDialogHero , cBossDialogZelda ,
          cFieldRemainsFire , cFieldRemainsOrGanon , cRaceAudience , cTalk , cDialog ,
          cScreenFadeS , cScreenFadeM , cScreenFadeL , cScreenFadeLogo , cScreenFadeForce ,
          cHomeMenu , cEvtBgmReduce , cEvtBgmMute , cEvtEnvReduce , cEvtWorldMute ,
          cTmlnWorldMute , cTmlnThruShake , cTmlnThruShakeWeather , cTmlnMovie , cTmlnLoading ,
          cTitleMute , cEventSkip , cEventSkipBeam , cPlayTimeOver , cExplosion , cImpact ,
          cLocationUI , cWaveShockL , cParasailOpen , cDive , cHorseJump , cFairyRecover ,
          cLightningNear , cExplosionRemote , cEnemyWeaponSwing , cEnemyImpact , cCustomEvt ,
          cCustomEvt2)
// clang-format on

class DuckingMgr {
public:
    class Entry;

    DuckingMgr();
    virtual ~DuckingMgr();

    Entry* startDucking(DuckerType type);
    Entry* startDucking(const sead::SafeString& name);
    void stopDucking(const sead::SafeString& name, bool kill);
    void stopDucking(DuckerType type, bool kill);

private:
    sead::Buffer<Entry> mEntries;
    sead::Heap* mManualDuckingHeap = nullptr;
    bool mTargetOverflow = false;
};
KSYS_CHECK_SIZE_NX150(DuckingMgr, 0x28);

}  // namespace ksys::snd
