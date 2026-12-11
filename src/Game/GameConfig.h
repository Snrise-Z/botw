#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/GameConfig.h"

namespace uking {

class GameConfig : public ksys::GameConfig {
    SEAD_SINGLETON_DISPOSER(GameConfig)
    GameConfig();
    virtual ~GameConfig();

public:
    void initStubbed();
    bool returnTrue();
    const sead::SafeString& getSettingFilePath() const;
    const sead::SafeString& getConfigFilePath() const;
    const sead::SafeString& getSystemConfigFilePath() const;
};

}  // namespace uking
