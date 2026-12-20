#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

class GameSceneStatus {
    GameSceneStatus() = default;
    SEAD_SINGLETON_DISPOSER(GameSceneStatus)

public:
    virtual ~GameSceneStatus();

    void setIsTitleMonitoringOrDemo(bool value);
    bool isTitleMonitoringOrDemo() const { return mIsTitleMonitoringOrDemo; }
    void setIsGameplayStage(bool value);
    bool getField2B() const;
    bool isPanicBloodMoon() const;
    void setIsPanicBloodMoon(bool value);

    // TODO: name.
    bool isTitleMonitoring() const;

private:
    bool mIsTitleMonitoringOrDemo = false;  // 0x28
    bool mIsGameplayStage = false;          // 0x29
    bool _2a = true;                        // 0x2a
    bool _2b = false;                       // 0x2b
    bool mIsPanicBloodMoon = false;         // 0x2c
};
KSYS_CHECK_SIZE_NX150(GameSceneStatus, 0x30);

}  // namespace uking
