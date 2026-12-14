#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Variant of the polar coordinate player camera that follows another actor and can
/// additionally offset the latitude, longitude, distance and field of view.
class CameraEventPolarCoordPlayerRel : public CameraEventPolarCoordPlayer {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayerRel, CameraEventPolarCoordPlayer)
public:
    explicit CameraEventPolarCoordPlayerRel(const InitArg& arg);
    ~CameraEventPolarCoordPlayerRel() override;

protected:
    void loadEventParamsImpl_() override;
    void initParams() override;
    void updateTargetActors() override;
    void applyReviseModeMaybe() override;
    f32 getLatitude() override;
    f32 getLongitude() override;
    f32 getRadius() override;
    f32 getFovy() override;
    void getAtPos(sead::Vector3f* out) override;
    void getFirstActorPos(sead::Vector3f* out) override;
    void getSecondActorPos(sead::Vector3f* out) override;
    bool isInstant() override;
    f32 getRemainingRate() override;
    s32 getTargetActorIdx(s32 index) override;
    s32 getIgnoreCollisionActorIdx() override;
    bool isRefreshCachedActorMtx() override;

    // 0x1dc
    s32 mOtherActorIdx{-1};
    // 0x1e0
    s32 mAtCalcMode{3};
    // 0x1e4
    s32 mFovyCalcMode{1};
    // 0x1e8
    s32 mReviseMode{1};
    // 0x1f0
    uking::act::SineEaseTimer mEaseTimer;
    // dynamic_param at offset 0x210
    s32* mOtherActor_d{};
    // dynamic_param at offset 0x218
    s32* mAtCalcMode_d{};
    // dynamic_param at offset 0x220
    s32* mFovyCalcMode_d{};
    // dynamic_param at offset 0x228
    s32* mReviseMode_d{};
    // dynamic_param at offset 0x230
    s32* mActorIgnoringCollision_d{};
    // dynamic_param at offset 0x238
    f32* mLatOffset_d{};
    // dynamic_param at offset 0x240
    f32* mLngOffset_d{};
    // dynamic_param at offset 0x248
    f32* mRadiusOffset_d{};
    // dynamic_param at offset 0x250
    f32* mFovyParam_d{};
    // dynamic_param at offset 0x258
    f32* mTime_d{};
    // dynamic_param at offset 0x260
    bool* mReverseOrder_d{};
    // dynamic_param at offset 0x268
    sead::SafeString mActorNameForOtherActor_d;
    // dynamic_param at offset 0x278
    sead::SafeString mUniqueNameForOtherActor_d;
    // dynamic_param at offset 0x288
    sead::Vector3f* mAtParam_d{};
};

KSYS_CHECK_SIZE_NX150(CameraEventPolarCoordPlayerRel, 0x290);

}  // namespace uking::action
