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

    u32 _6c0 = 0;
    u8 _6c4 = 0;
    sead::FixedSafeString<256> _6c8;

    // The remaining members have not been decompiled yet.
    u8 _7e0 = 0;
    u8 _7e1[3];
    u8 _7e4[0xd] = {};
    u8 _7f1[3];
    u8 _7f4[0xf] = {};
    s32 _804 = -1;
    u32 _808 = 0;
    u8 mAutoPlacementEnabled = 1;  // 0x80c
    u8 _80d = 1;
    u8 _80e[0xf] = {};
    u8 _81d[3];
    u8 _820[8] = {};
    u8 _828[5] = {};
    bool mTerrainLoadingDisabled = false;  // 0x82d
    u8 _82e[9] = {};
    u8 _837[1];
    u8 _838[8] = {};
};
KSYS_CHECK_SIZE_NX150(GameConfig, 0x840);

}  // namespace uking
