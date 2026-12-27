#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraEventMultiTalkTargetInfo.h"
#include "Game/Actor/Camera/actCameraEventMultiTalkTargetMaybe.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMultiTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMultiTalk, CameraEvent)
public:
    explicit CameraEventMultiTalk(const InitArg& arg);
    ~CameraEventMultiTalk() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override;
    void loadEventParamsImpl_() override;

private:
    void findTargetsAndCheckAllFound();
    void failIfTargetsWaitTimedOut();

    static constexpr s32 cNumTargets = 3;
    static constexpr u8 cAllTargetsFound = 1;

    sead::Vector3f mTargetsCenterAt = sead::Vector3f::zero;
    f32 mLatitude = 0.0f;
    f32 mLatitudeOffset = 0.0f;
    sead::Vector3f mTargetAt = sead::Vector3f::zero;
    sead::Vector3f mAtOffset = sead::Vector3f::zero;
    f32 mRadius = 0.0f;
    f32 mRadiusOffset = 0.0f;
    f32 mFovyOffset = 0.0f;
    f32 mTwistOffset = 0.0f;
    f32 mFitDistance = 0.0f;
    act::SineEaseTimer mTimer;
    sead::SafeArray<act::CameraEventMultiTalkTargetMaybe, cNumTargets> mTargets;
    s32 mTargetWaitFrames = 0;
    const f32* mLatMin_s{};
    const f32* mLatMax_s{};
    const f32* mLatStickScale_s{};
    const f32* mLngStickScale_s{};
    const f32* mRadiusOffset_s{};
    const f32* mConnect_s{};
    f32* mFovy_d{};
    sead::SafeArray<act::CameraEventMultiTalkTargetInfo, cNumTargets> mTargetInfo;
    f32 mLatMin = 0.0f;
    f32 mLatMax = 0.0f;
    f32 mRadiusOffsetParam = 0.0f;
    f32 mFovy = 0.0f;
    f32 mConnect = 0.0f;
    u8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(CameraEventMultiTalk, 0x330);

}  // namespace uking::action
