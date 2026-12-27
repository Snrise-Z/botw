#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Enemy;

/// The bone handles of the enemy's eye lids and the offsets and flags used to animate them.
class EnemyEyeLidBones {
public:
    /* 0x000 */ Enemy* mEnemy = nullptr;
    /* 0x008 */ ksys::act::BoneHandle mBoneHandle0;
    /* 0x0b0 */ ksys::act::BoneHandle mBoneHandle1;
    /// The indices of the eye lid bones, or -1 if the bones were not found.
    /* 0x158 */ s32 mBoneIndex0 = -1;
    /* 0x15c */ s32 mBoneIndex1 = -1;
    /// The offsets that are applied to the eye lid bones.
    /* 0x160 */ sead::Vector3f mOffset0;
    /* 0x16c */ sead::Vector3f mOffset1;
    /* 0x178 */ f32 mPhaseTimer;
    /* 0x17c */ s32 mPhase;
    /* 0x180 */ s32 mRemainingBlinks;
    /* 0x184 */ sead::Vector3f mCloseOffset;
    /* 0x190 */ bool mActive;
    /* 0x191 */ bool mBonesInitialized;
    /* 0x192 */ bool mUnbindPending;
    /* 0x193 */ bool mBonesBound;

    void startBlink(s32 count);
};
KSYS_CHECK_SIZE_NX150(EnemyEyeLidBones, 0x198);

/// Unbinds the enemy's eye lid bone handles and resets the eye lid animation state.
void unbindEnemyEyeLidBones(EnemyEyeLidBones* eye_lids);

}  // namespace uking::act
