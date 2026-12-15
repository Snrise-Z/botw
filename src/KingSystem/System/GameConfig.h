#pragma once

#include <devenv/seadGameConfig.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class GameConfig : public sead::GameConfig {
public:
    GameConfig();
    virtual ~GameConfig();

    static GameConfig* getInstance() { return sInstancePtr; }

    struct FileWriteCallback {
        virtual ~FileWriteCallback();
        virtual void save();

        void* mBuffer = nullptr;  // 0x8
    };
    KSYS_CHECK_SIZE_NX150(FileWriteCallback, 0x10);

    // Reserved space between sead::GameConfig and the ksys members below. No code in the
    // binary reads or writes it.
    u8 _160[0x180 - sizeof(sead::GameConfig)];  // 0x160

    FileWriteCallback mFileWriteCallback;  // 0x180
    bool _190 = false;                     // 0x190
    /// uking::StageSelect::printVersionInfo enables sead::DebugMenu on a Start press while this
    /// string is empty; a non-empty value leaves the debug menu disabled.
    sead::FixedSafeString<256> mDebugMenuDisableString;  // 0x198
    bool _2b0 = false;                                   // 0x2b0
    bool _2b1 = false;                                   // 0x2b1
    bool _2b2 = false;                                   // 0x2b2
    /// ksys::InitializeApp disables the audio system and the sound manager when set.
    bool mDisableSound = false;  // 0x2b3
    bool _2b4 = false;           // 0x2b4
    /// The actor debug dump notes that action and property updates are minimized while clear.
    bool mDisableUpdateMinimization = false;  // 0x2b5
    bool _2b6 = true;                         // 0x2b6
    bool _2b7 = false;                        // 0x2b7
    sead::FixedSafeString<256> _2b8;          // 0x2b8
    /// ksys::InitializeApp skips loading Local/Actor/ActorInfo.product.byml when set.
    bool mSkipLocalActorInfo = false;  // 0x3d0
    bool _3d1 = true;                  // 0x3d1
    s32 _3d4 = -1;                     // 0x3d4
    /// WarpSafeTagRoot/WarpTagRoot apply the warp mist while set; the graphics model-name
    /// classifier also bails out early while set.
    bool mEnableWarpMist = false;         // 0x3d8
    bool mSkipBymlSarcSizeCheck = false;  // 0x3d9
    /// GameScene::preCalc skips the panic-blood-moon reporting block while set.
    bool mSkipBloodMoonReport = false;           // 0x3da
    bool _3db = false;                           // 0x3db
    bool mDisableVillagers = false;              // 0x3dc
    bool mIsPatrol = false;                      // 0x3dd
    sead::FixedSafeString<32> _3e0;              // 0x3e0
    bool _418 = false;                           // 0x418
    bool mIsBootupPatrol = false;                // 0x419
    sead::FixedSafeString<256> mPatrolFeatures;  // 0x420
    sead::FixedSafeString<256> _538;             // 0x538
    sead::FixedSafeString<16> _650;              // 0x650
    /// uking::ui::Manager::init mirrors this into its render layer state.
    bool mEnableUiRenderLayer = false;  // 0x678
    /// ksys::preInitializeApp passes no debug heap to SoundResource::init while set.
    bool mDisableSoundDebugHeap = false;  // 0x679

private:
    static GameConfig* sInstancePtr;
};
KSYS_CHECK_SIZE_NX150(GameConfig, 0x680);

}  // namespace ksys
