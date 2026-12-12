#include "Game/GameConfig.h"

namespace uking {

// NON_MATCHING: createInstance inlines the constructor. The compiler schedules the constructor's
// field initialisation differently and coalesces two adjacent one-byte flag stores into a single
// wider store; the fields and their values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(GameConfig)

static GameConfig::ConfigFilePaths sConfigFilePaths = {
    0,
    0x8004ef,
    "Debug/GameConfigSettingForGameROM.xml",
    "Debug/GameConfigForGameROM.xml",
    "Debug/SystemGameConfigForGameROM.xml",
};

GameConfig::~GameConfig() {}

void GameConfig::initStubbed() {}

const sead::SafeString& GameConfig::getSettingFilePath() const {
    return sConfigFilePaths.settingFilePath;
}

const sead::SafeString& GameConfig::getConfigFilePath() const {
    return sConfigFilePaths.configFilePath;
}

const sead::SafeString& GameConfig::getSystemConfigFilePath() const {
    return sConfigFilePaths.systemConfigFilePath;
}

bool GameConfig::returnTrue() {
    return true;
}

}  // namespace uking
