#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventMovePosBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosBase, CameraEvent)
public:
    explicit CameraEventMovePosBase(const InitArg& arg);
    ~CameraEventMovePosBase() override;

protected:
    void loadEventParamsImpl_() override;

    // 0x4c: camera states, actor links, matrices and timers; still unnamed until the base
    // class itself is decompiled
    alignas(4) u8 _4c[0x1e4];
    // static_param at offset 0x230
    const f32* mAtX_s{};
    // static_param at offset 0x238
    const f32* mAtY_s{};
    // static_param at offset 0x240
    const f32* mAtZ_s{};
    // static_param at offset 0x248
    const f32* mPosX_s{};
    // static_param at offset 0x250
    const f32* mPosY_s{};
    // static_param at offset 0x258
    const f32* mPosZ_s{};
    // static_param at offset 0x260
    const f32* mFovy_s{};
    // static_param at offset 0x268
    const bool* mUse_s{};
    // static_param at offset 0x270
    const s32* mTargetActor1_s{};
    // static_param at offset 0x278
    const s32* mTargetActor2_s{};
    // static_param at offset 0x280
    const s32* mAtAppendMode_s{};
    // static_param at offset 0x288
    const s32* mPosAppendMode_s{};
    // static_param at offset 0x290
    const s32* mFovyAppendMode_s{};
    // static_param at offset 0x298
    const s32* mMotionMode_s{};
    // static_param at offset 0x2a0
    const s32* mBaseMode_s{};
    // dynamic_param at offset 0x2a8
    s32* mReviseModeEnd_d{};
    // dynamic_param at offset 0x2b0
    f32* mLatShiftRange_d{};
    // dynamic_param at offset 0x2b8
    f32* mLngShiftRange_d{};
    // dynamic_param at offset 0x2c0
    s32* mActorIgnoringCollision_d{};
    // dynamic_param at offset 0x2c8
    f32* mCount_d{};
    // dynamic_param at offset 0x2d0
    f32* mCushion_d{};
    // dynamic_param at offset 0x2d8
    bool* mStartCalcOnly_d{};
    // dynamic_param at offset 0x2e0
    bool* mCollisionInterpolateSkip_d{};
    // static_param at offset 0x2e8
    sead::SafeString mActorName1_s;
    // static_param at offset 0x2f8
    sead::SafeString mActorName2_s;
    // static_param at offset 0x308
    sead::SafeString mUniqueName1_s;
    // static_param at offset 0x318
    sead::SafeString mUniqueName2_s;
    // static_param at offset 0x328
    sead::SafeString mGameDataVec3fCameraPos_s;
    // static_param at offset 0x338
    sead::SafeString mGameDataVec3fCameraAt_s;
    // 0x348
    u8 _348[0x18];
};

KSYS_CHECK_SIZE_NX150(CameraEventMovePosBase, 0x360);

}  // namespace uking::action
