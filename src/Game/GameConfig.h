#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/System/GameConfig.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class AutoPlacementMgr;

class GameConfig : public ksys::GameConfig, public sead::IDisposer {
    GameConfig() = default;
    SEAD_SINGLETON_DISPOSER(GameConfig)

public:
    virtual ~GameConfig();

    void initStubbed();

    virtual const sead::SafeString& getSettingFilePath() const;
    virtual const sead::SafeString& getConfigFilePath() const;
    virtual const sead::SafeString& getSystemConfigFilePath() const;
    virtual bool returnTrue();

    bool isTerrainLoadingDisabled() const { return mTerrainLoadingDisabled; }

    bool isUiManagerFlagSet() const { return mUiManagerFlag; }

    bool isOutsideDungeon() const { return mIsOutsideDungeon; }

    // Paths of the configuration files, set up once at startup.
    struct ConfigFilePaths {
        u32 _0;                                 // 0x00
        u32 _4;                                 // 0x04
        sead::SafeString settingFilePath;       // 0x08
        sead::SafeString configFilePath;        // 0x18
        sead::SafeString systemConfigFilePath;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(ConfigFilePaths, 0x38);

private:
    friend class AutoPlacementMgr;

    u32 _6c0 = 0;                     // 0x6c0
    u8 _6c4 = 0;                      // 0x6c4
    sead::FixedSafeString<256> _6c8;  // 0x6c8

    // The bytes below are all set up once at startup. Only a handful of them are consulted at
    // runtime; the rest are debug/stage-selection settings that the shipped build leaves at their
    // default values. mUiManagerFlag is only mirrored into uking::ui::Manager and not read back.
    u8 _7e0 = 0;                                 // 0x7e0
    u8 _7e1[0x3];                                // 0x7e1
    u8 _7e4[0xd] = {};                           // 0x7e4
    u8 _7f1[0x3];                                // 0x7f1
    u8 _7f4[0xf] = {};                           // 0x7f4
    s32 _804 = -1;                               // 0x804
    u8 _808[0x2] = {};                           // 0x808
    bool mIsStaminaDecreaseDisabled = false;     // 0x80a
    bool mIsPlayerStatusUpdateDisabled = false;  // 0x80b
    u8 mAutoPlacementEnabled = 1;                // 0x80c
    bool mLoadAllPreactors = true;               // 0x80d
    u8 _80e[0x8] = {};                           // 0x80e
    bool mIsOutsideDungeon = false;              // 0x816
    u8 _817 = 0;                                 // 0x817
    bool mDisableDgnMerge = false;               // 0x818
    bool mDisableGrudgeMerge = false;            // 0x819
    bool mUnloadStageOnGameOver = false;         // 0x81a
    bool mUiManagerFlag = false;                 // 0x81b
    u8 _81c = 0;                                 // 0x81c
    u8 _81d[0x3];                                // 0x81d
    u8 _820[0x8] = {};                           // 0x820
    u8 _828[0x5] = {};                           // 0x828
    bool mTerrainLoadingDisabled = false;        // 0x82d
    u8 _82e[0x9] = {};                           // 0x82e
    u8 _837;                                     // 0x837
    u8 _838[0x8] = {};                           // 0x838
};
KSYS_CHECK_SIZE_NX150(GameConfig, 0x840);

}  // namespace uking
