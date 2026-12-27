#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventTalkManualCtrlBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrlBase, CameraEvent)
public:
    explicit CameraEventTalkManualCtrlBase(const InitArg& arg);
    ~CameraEventTalkManualCtrlBase() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;
    bool isTalkCamera() const override;
    s32 getSoundListenerMode() const override;

    virtual void calcCurrentLat(f32* out);
    virtual void calcCurrentLng(f32* out);
    virtual void onParamsUpdated();
    virtual bool shouldFinish() const;
    virtual f32 getLatMin() const;
    virtual f32 getLatMax() const;
    virtual f32 getLatStickScale() const;
    virtual f32 getLngStickScale() const;
    virtual f32 getDistanceMin() const;
    virtual f32 getDistanceMax() const;
    virtual f32 getRadiusNear() const;
    virtual f32 getRadiusFar() const;
    virtual f32 getFovyNear() const;
    virtual f32 getFovyFar() const;
    virtual f32 getCount() const;
    virtual f32 getConnect() const;
    virtual bool isNoConnect() const;

    ksys::act::BaseProcLink mTargetLink;
    sead::Vector3f mTargetPos;
    f32 mLatitude;
    f32 mLatitudeOffset;
    f32 mLongitude;
    f32 mLongitudeOffset;
    sead::Vector3f mTargetAt;
    sead::Vector3f mAtOffset;
    f32 mRadius = 0.0f;
    f32 mRadiusOffset = 0.0f;
    f32 mFovy = 0.0f;
    f32 mFovyOffset = 0.0f;
    f32 mTwistOffset = 0.0f;
    f32 mFitDistance = 0.0f;
    f32 mElapsed = 0.0f;
    act::SineEaseTimer mTimer;
    f32* mHeightOffset_d{};
    f32 mLatMin = 0.0f;
    f32 mLatMax = 0.0f;
    f32 mRadiusNear = 0.0f;
    f32 mRadiusFar = 0.0f;
    f32 mFovyNear = 0.0f;
    f32 mFovyFar = 0.0f;
    f32 mConnect = 0.0f;
    u8 mPendingFlags{};
    u8 mInterpolationFlags{};
};
KSYS_CHECK_SIZE_NX150(CameraEventTalkManualCtrlBase, 0xf8);

}  // namespace uking::action
