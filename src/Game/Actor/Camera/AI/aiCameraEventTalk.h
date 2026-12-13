#pragma once

#include "Game/Actor/Camera/AI/aiCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class CameraEventTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalk, CameraEvent)
public:
    explicit CameraEventTalk(const InitArg& arg);
    ~CameraEventTalk() override = default;

protected:
    virtual bool m44() const;
    virtual f32 getHeightOffset() const;
    virtual bool isAutoMode() const;
    virtual f32 getCount() const;
    virtual bool isNoConnect() const;
    virtual void initSavePoint();
    virtual void initCameraPose();
    virtual void addAutoParamsMaybe();
    virtual void addManualParamsMaybe();

    // 0x48
    ksys::act::BaseProcLink mBaseProcLink;
    // 0x58
    /// Normalized sound listener mode (0 or 1), derived from m44().
    u8 mSoundListenerMode;
    // 0x5c
    /// Talk camera control mode: 0 = auto, 1 = manual, 2 = undecided.
    s32 mCtrlMode;
    // 0x60
    u8 _60[4]{};
};

}  // namespace uking::ai
