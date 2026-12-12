#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/System/GameConfig.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class GameConfig : public ksys::GameConfig, public sead::IDisposer {
    GameConfig() = default;
    SEAD_SINGLETON_DISPOSER(GameConfig)

public:
    virtual ~GameConfig();

    void initStubbed();
    bool returnTrue();
    const sead::SafeString& getSettingFilePath() const;
    const sead::SafeString& getConfigFilePath() const;
    const sead::SafeString& getSystemConfigFilePath() const;

private:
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
    u8 _80c = 1;
    u8 _80d = 1;
    u8 _80e[0xf] = {};
    u8 _81d[3];
    u8 _820[8] = {};
    u8 _828[0xf] = {};
    u8 _837[1];
    u8 _838[8] = {};
};
KSYS_CHECK_SIZE_NX150(GameConfig, 0x840);

}  // namespace uking
