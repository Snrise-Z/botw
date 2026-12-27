#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalkManualCtrlRet : public CameraEventTalkManualCtrlBase {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrlRet, CameraEventTalkManualCtrlBase)
public:
    explicit CameraEventTalkManualCtrlRet(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    void calcCurrentLat(f32* out) override;
    void calcCurrentLng(f32* out) override;
    void onParamsUpdated() override;
    bool shouldFinish() const override;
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
    f32 getCount() const override;
    f32 getConnect() const override;
    bool isNoConnect() const override;

private:
    const s32* mSavePoint_s{};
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
    f32* mCount_d{};
    bool* mReturn_d{};
    bool* mNoConnect_d{};
    s32 mSavePoint = 0;
};
KSYS_CHECK_SIZE_NX150(CameraEventTalkManualCtrlRet, 0x178);

}  // namespace uking::action
