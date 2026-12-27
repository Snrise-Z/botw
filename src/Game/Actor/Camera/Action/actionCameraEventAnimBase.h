#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::map {
class Object;
}

namespace uking::action {

class CameraEventAnimBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventAnimBase, CameraEvent)
public:
    explicit CameraEventAnimBase(const InitArg& arg);
    ~CameraEventAnimBase() override = default;

protected:
    bool shouldSetCameraFlag4000() const override;
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override;
    bool handleMessage_(const ksys::Message& message) override;

    virtual void resetElapsedTime();
    virtual void updateElapsedTime();
    virtual f32 getElapsedTime() const;
    virtual void getSceneName(sead::BufferedSafeString* name);
    virtual bool isAbsolute() const;

    virtual u8 getTargetActor() const;
    virtual void initTargetActor();
    virtual const sead::SafeString& getActorName() const;
    virtual const sead::SafeString& getUniqueName() const;
    virtual u8 getTargetActorPosReferenceMode() const;
    virtual void initTargetActorPosReferenceMode();
    virtual u8 getTargetActorDirReferenceMode() const;
    virtual void initTargetActorDirReferenceMode();
    virtual bool isAccept1FrameDelay() const;
    virtual void loadEventParamsImpl_() override;

    void resolveTargetActorLink();
    void updateTargetActorMtx();
    void onTargetActorFound(ksys::act::ActorLinkConstDataAccess* accessor);
    void onTargetPreActorFound(ksys::map::Object* object);
    void updateTargetActor();
    void checkTargetWaitTimeout();

    enum class TargetState : s32 { Pending, None, Actor, PreActor };
    enum class TargetType { None = -1, EventActor, Player, Speaker, NamedActor };
    static constexpr u8 cHasTargetMtx = 1;

    // 0x50
    ksys::act::BaseProcLink mBaseProcLink;
    // 0x60
    sead::Matrix34f mTargetActorMtx;
    // 0x90
    TargetState mTargetState = TargetState::Pending;
    // 0x94
    sead::Vector3f mCameraOffset;
    // 0xa0
    f32 mPolarCoordX{};
    f32 mPolarCoordY{};
    f32 mPolarCoordZ{};
    // 0xac
    f32 mCameraAngleX{};
    f32 mCameraAngleY{};
    // 0xb4
    f32 mCurrentFocalLength{};
    f32 mTargetFocalLength{};
    // 0xc0
    uking::act::SineEaseTimer mTimer;
    // 0xe0
    sead::SafeString mSceneName;
    // 0xf0
    sead::SafeString mCameraName;
    // 0x100
    f32* mStartFrame_d{};
    // 0x108
    f32* mEndFrame_d{};
    // 0x110
    f32* mDOFStartFrame_d{};
    // 0x118
    f32* mFocalLength_d{};
    // 0x120
    f32* mAperture_d{};
    // 0x128
    f32* mDOFBlurStart_d{};
    // 0x130
    f32* mDOFEndFrame_d{};
    // 0x138
    f32* mFocalLengthEnd_d{};
    // 0x140
    f32* mApertureEnd_d{};
    // 0x148
    f32* mDOFBlurEnd_d{};
    // 0x150
    f32* mOverwriteAtDist_d{};
    // 0x158
    f32* mInterpolateCount_d{};
    // 0x160
    bool* mDOFUse_d{};
    // 0x168
    bool* mOverwriteAt_d{};
    // 0x170
    bool* mBgCheck_d{};
    // 0x178
    s16 mTargetWaitFrames{};
    // 0x17a
    u8 mFlags{};
};

KSYS_CHECK_SIZE_NX150(CameraEventAnimBase, 0x180);

}  // namespace uking::action
