#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "Game/Actor/System/MessageReceiverMagneFollowRatio.h"
#include "Game/Screen.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class MagneMgr {
    SEAD_SINGLETON_DISPOSER(MagneMgr)

public:
    MagneMgr();
    ~MagneMgr();

    void init();

    /// Whether a Magnesis target is currently in range.
    bool isMagneTargetInRange() const;

    /// Whether Magnesis is currently holding an object.
    bool isMagneGrabbingTarget() const { return mIsGrabbingTarget; }

    class GrabState {
    public:
        GrabState();

    private:
        struct Slot {
            /* 0x00 */ f32 mTimer;
            /* 0x04 */ f32 mScaleX;
            /* 0x08 */ f32 mScaleY;
            /* 0x0c */ f32 mRotation = 0.0f;
        };

        struct Entry {
            /* 0x00 */ u64 mId;
            /* 0x08 */ f32 mRatio;
        };

        /* 0x000 */ Slot mSlots[16];
        /* 0x100 */ MessageReceiverMagneFollowRatio mFollowRatio;
        /* 0x138 */ Entry mEntries[4];
        /* 0x178 */ sead::Vector3f mVec1;
        /* 0x184 */ f32 mRotationXY[2];
        /* 0x18c */ sead::Vector3f mVec2;
        /* 0x198 */ u8 _198[0x24];
        /* 0x1bc */ f32 mRotationZ;
        /* 0x1c0 */ f32 mRotationScale;
    };
    KSYS_CHECK_SIZE_NX150(GrabState, 0x1c8);

private:
    /* 0x020 */ u64 _20 = 0;
    /* 0x028 */ u64 _28 = 0;
    /* 0x030 */ u64 _30 = 0;
    /* 0x038 */ u64 _38 = 0;
    /* 0x040 */ u64 _40 = 0;
    /* 0x048 */ u64 _48 = 0;
    /* 0x050 */ u32 _50 = 0;
    /* 0x058 */ Screen mScreen;
    /* 0x0a8 */ ksys::act::BaseProcLink mGrabbedActorLink;
    /* 0x0b8 */ ksys::act::BaseProcLink mGrabbedActorLink2;
    /* 0x0c8 */ ksys::act::BaseProcLink mMagneForceActorLink;
    /* 0x0d8 */ bool mIsGrabbing[2];
    /* 0x0dc */ sead::Vector3f mMagneForcePos[2];
    /* 0x0f4 */ f32 mMagneForceRadius[2];
    /* 0x0fc */ bool mGrabCancelRequested[2];
    /* 0x0fe */ bool mGrabForceOffRequested[2];
    /* 0x100 */ sead::Vector3f mGrabbedTargetPos = sead::Vector3f::zero;
    /* 0x10c */ sead::Vector3f mMagneTargetPos = sead::Vector3f::zero;
    /* 0x118 */ u64 _118 = 0;
    /* 0x120 */ f32 _120 = 0.0f;
    /* 0x124 */ f32 mMagneForceDamp = 0.1f;
    /* 0x128 */ f32 mMagneForceVelRate = 0.7f;
    /* 0x12c */ f32 _12c = 0.0f;
    /* 0x130 */ f32 mMaxMagneForceRange = 20.0f;
    /* 0x134 */ f32 mObjectTerror = 2.0f;
    /* 0x138 */ u64 _138 = 0;
    /* 0x140 */ s64 _140 = -1;
    /* 0x148 */ u32 _148 = 1;
    /* 0x150 */ GrabState mGrabState;
    /* 0x318 */ u64 _318 = 0;
    /* 0x320 */ u64 _320 = 0;
    /* 0x328 */ u8 mIsMagneForceActive = 0;    // 0x328
    /* 0x329 */ u8 mIsTargetInRange = 0;       // 0x329
    /* 0x32a */ u8 mHasNewTargetMaybe = 0;     // 0x32a
    /* 0x32b */ u8 _32b = 0;                   // 0x32b
    /* 0x32c */ u8 mTargetIsGrabbedMaybe = 0;  // 0x32c
    /* 0x32d */ u8 mIsGrabbingTarget = 0;      // 0x32d
    /* 0x32e */ u8 mConnectEffectActive = 0;   // 0x32e
    /* 0x32f */ u8 _32f = 0;                   // 0x32f
    /* 0x330 */ u16 _330 = 0;
    /* 0x332 */ u8 _332[0x6];
};
KSYS_CHECK_SIZE_NX150(MagneMgr, 0x338);

}  // namespace uking
