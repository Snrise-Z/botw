#include "Game/Scene/GameSceneStatus.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(GameSceneStatus)

void GameSceneStatus::setIsTitleMonitoringOrDemo(bool value) {
    mIsTitleMonitoringOrDemo = value;
}

void GameSceneStatus::setIsGameplayStage(bool value) {
    mIsGameplayStage = value;
}

bool GameSceneStatus::getField2B() const {
    return _2b;
}

bool GameSceneStatus::isPanicBloodMoon() const {
    return mIsPanicBloodMoon;
}

void GameSceneStatus::setIsPanicBloodMoon(bool value) {
    mIsPanicBloodMoon = value;
}

bool GameSceneStatus::isTitleMonitoring() const {
    return false;
}

}  // namespace uking
