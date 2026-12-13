#include "KingSystem/Sound/sndBgm.h"

#include <new>

#include "KingSystem/GameData/gdtManager.h"

namespace ksys::snd {

// NON_MATCHING: instruction scheduling only. The stores that initialise the base's fields are
// emitted in a different order (the flag-handle store is moved after the pointer stores).
SilenceBgm::SilenceBgm(const BgmArg& arg) {
    _8 = false;
    mType = arg.type;
    mBgmSilencer = nullptr;
    mBgmSilencerS = nullptr;
    _20 = false;
    mFlagHandle = gdt::InvalidHandle;
    mFlagHandle = gdt::Manager::instance()->getBoolHandle("AnimalMaster_Appearance");
    init(arg);
}

// NON_MATCHING: the logic is identical; this compiler duplicates the null check at the end of
// every switch case instead of sharing a single epilogue block (instruction scheduling only).
Bgm* allocBgm(const BgmArg& arg) {
    Bgm* bgm = nullptr;

    switch (arg.type) {
    case 0:
        bgm = new (arg.heap, std::nothrow) EnvBgm(arg);
        break;
    case 1:
        bgm = new (arg.heap, std::nothrow) TemperatureBgm(arg);
        break;
    case 2:
        bgm = new (arg.heap, std::nothrow) HorseBgm(arg);
        break;
    case 3:
        bgm = new (arg.heap, std::nothrow) FieldBattleBgm(arg);
        break;
    case 4:
        bgm = new (arg.heap, std::nothrow) SilenceBgm(arg);
        break;
    case 5:
        bgm = new (arg.heap, std::nothrow) SpotBgmMgr(arg);
        break;
    case 6:
        bgm = new (arg.heap, std::nothrow) MazeForestBgm(arg);
        break;
    case 7:
        bgm = new (arg.heap, std::nothrow) BigMazeBgm(arg);
        break;
    case 8:
        bgm = new (arg.heap, std::nothrow) AnimalMasterBgm(arg);
        break;
    case 9:
        bgm = new (arg.heap, std::nothrow) BloodyMoonBgm(arg);
        break;
    case 10:
        bgm = new (arg.heap, std::nothrow) CastleBgm(arg);
        break;
    case 11:
        bgm = new (arg.heap, std::nothrow) GolemGiantBgm(arg, "GolemBgm");
        break;
    case 12:
        bgm = new (arg.heap, std::nothrow) GolemGiantBgm(arg, "GiantBgm");
        break;
    case 13:
        bgm = new (arg.heap, std::nothrow) SandwormBgm(arg);
        break;
    case 14:
        bgm = new (arg.heap, std::nothrow) AssassinSeniorBgm(arg);
        break;
    case 15:
        bgm = new (arg.heap, std::nothrow) DragonBgm(arg);
        break;
    case 16:
        bgm = new (arg.heap, std::nothrow) GuardianBgm(arg);
        break;
    case 17:
        bgm = new (arg.heap, std::nothrow) GuardianFixedBgm(arg);
        break;
    case 18:
        bgm = new (arg.heap, std::nothrow) DungeonBattleBgm(arg);
        break;
    case 19:
        bgm = new (arg.heap, std::nothrow) DungeonNormalBgm(arg);
        break;
    case 20:
        bgm = new (arg.heap, std::nothrow) DungeonRewardBgm(arg);
        break;
    case 21:
        bgm = new (arg.heap, std::nothrow) TutorialDungeonBattleBgm(arg);
        break;
    case 22:
    case 23:
    case 24:
    case 25:
    case 34:
        bgm = new (arg.heap, std::nothrow) RemainsNormalBgm(arg);
        break;
    case 26:
        bgm = new (arg.heap, std::nothrow) GanonGrudgeBattleBgm(arg);
        break;
    case 27:
    case 28:
    case 29:
    case 30:
        bgm = new (arg.heap, std::nothrow) CurseGanonBgm(arg);
        break;
    case 31:
        bgm = new (arg.heap, std::nothrow) GanonBgm(arg);
        break;
    case 32:
        bgm = new (arg.heap, std::nothrow) GanonBeastBgm(arg);
        break;
    case 35:
        bgm = new (arg.heap, std::nothrow) FinalTrialBossBattleBgm(arg);
        break;
    case 36:
        bgm = new (arg.heap, std::nothrow) OneHitKillTrialBgm(arg);
        break;
    default:
        break;
    }

    if (bgm != nullptr && sead::IsDerivedFrom<PrioritizedBgm>(bgm))
        addBgmToPriorityList(&bgm->mBgmSilencer);

    return bgm;
}

}  // namespace ksys::snd
