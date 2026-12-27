#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalkManualCtrl : public CameraEventTalkManualCtrlBase {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrl, CameraEventTalkManualCtrlBase)
public:
    explicit CameraEventTalkManualCtrl(const InitArg& arg);
    ~CameraEventTalkManualCtrl() override;

protected:
    void loadEventParamsImpl_() override;
    f32 getLatMin() const override;
    f32 getLatMax() const override;
    f32 getLatStickScale() const override;
    f32 getLngStickScale() const override;
    f32 getDistanceMin() const override;
    f32 getDistanceMax() const override;
    f32 getRadiusNear() const override;
    f32 getRadiusFar() const override;
    f32 getFovyNear() const override;
    f32 getFovyFar() const override;
    f32 getConnect() const override;
    bool isNoConnect() const override;

private:
    const f32* mLatMin_s{};
    const f32* mLatMax_s{};
    const f32* mLatStickScale_s{};
    const f32* mLngStickScale_s{};
    const f32* mDistanceMin_s{};
    const f32* mDistanceMax_s{};
    const f32* mRadiusNear_s{};
    const f32* mRadiusFar_s{};
    const f32* mFovyNear_s{};
    const f32* mFovyFar_s{};
    const f32* mConnect_s{};
    bool* mNoConnect_d{};
};
KSYS_CHECK_SIZE_NX150(CameraEventTalkManualCtrl, 0x158);

inline CameraEventTalkManualCtrl::~CameraEventTalkManualCtrl() = default;

}  // namespace uking::action
