#pragma once

#include <prim/seadEnum.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// The type name is inferred. CreateBgm looks up these enumerators by their stringified names.
// clang-format off
SEAD_ENUM(BgmType,
          cEnv , cTemperature , cHorse , cFieldBattle , cSilence , cSpotBgmMgr , cMazeForest ,
          cBigMaze , cAnimalMaster , cBloodyMoon , cCastle , cGolem , cGiant , cSandworm ,
          cAssassinSenior , cDragon , cGuardian , cGuardianFixed , cDungeonBattle , cDungeonNormal ,
          cDungeonReward , cTutorialDungeonBattle , cRemainsNormalWind , cRemainsNormalElec ,
          cRemainsNormalFire , cRemainsNormalWater , cGanonGrudgeBattle , cCurseGanonWind ,
          cCurseGanonElec , cCurseGanonFire , cCurseGanonWater , cGanon , cGanonBeast , cEvent ,
          cFinalTrialNormal , cFinalTrialPriestBoss , cOneHitKillTrial , cCurseGanonWindR ,
          cCurseGanonElecR , cCurseGanonFireR , cCurseGanonWaterR , cInvalid)
// clang-format on
KSYS_CHECK_SIZE_NX150(BgmType, 0x4);

}  // namespace ksys::snd
