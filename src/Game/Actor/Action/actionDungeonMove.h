#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace ksys::snd {
class SoundProxy;
}

namespace uking::action {

class DungeonMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DungeonMove, ksys::act::ai::Action)
public:
    explicit DungeonMove(const InitArg& arg);
    ~DungeonMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void applyParams() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Finds the map object that a sound proxy was placed for and that is linked to this actor.
    ksys::map::Object* findSoundProxyObject() const;
    /// Emits the "Start" and "Move" SLink events, on the sound proxy if there is one.
    void playMoveSound();

    // static_param at offset 0x20
    const float* mAccel_s{};
    // dynamic_param at offset 0x28
    float* mDynMoveDis_d{};
    // map_unit_param at offset 0x30
    const int* mInitDgnPriority_m{};
    // map_unit_param at offset 0x38
    const int* mCameraPattern_m{};
    // map_unit_param at offset 0x40
    const float* mMoveSpeed_m{};
    // map_unit_param at offset 0x48
    const float* mCameraPower_m{};
    // map_unit_param at offset 0x50
    const float* mCameraRange_m{};

    /// Current position of the dungeon object.
    sead::Vector3f mPos = sead::Vector3f::zero;  // 0x58
    /// Position the object moves towards.
    sead::Vector3f mTargetPos = sead::Vector3f::zero;  // 0x64
    /// Current movement speed, ramped up towards mMaxSpeed.
    f32 mCurrentSpeed = 0.0;  // 0x70
    /// Speed requested by the "MoveSpeed" map unit parameter.
    f32 mMaxSpeed = 0.0;  // 0x74
    /// Index of the extra transform to use, from "InitDgnPriority".
    s32 mTransformIndex = 0;  // 0x78
    /// Rigid body group of the field body this action moves.
    ksys::phys::StaticCompoundRigidBodyGroup* mBodyGroup = nullptr;  // 0x80
    /// Index of the field body group to move, from the "FieldBodyGroup" map unit parameter.
    s32 mFieldBodyGroupIdx = -1;  // 0x88
    /// Whether the object has reached its target position.
    bool mArrived = false;  // 0x8c
    /// Handle of the "Move" sound that is being played.
    xlink2::HandleSLink* mHandle = nullptr;  // 0x90
};
KSYS_CHECK_SIZE_NX150(DungeonMove, 0x98);

}  // namespace uking::action
