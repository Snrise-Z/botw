#include "Game/GameConfig.h"

namespace uking {

// NON_MATCHING: createInstance inlines the constructor. The compiler orders and schedules the
// field initialisation stores differently (register allocation and store order differ); the fields
// and their values are identical.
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
