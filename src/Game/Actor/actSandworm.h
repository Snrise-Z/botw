#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include <random/seadRandom.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::act {

class SandwormTerrainPatchHandle;

void disableAtkRigidBodies(ksys::act::Actor* actor);
void clearAttackSensorActiveFlags(ksys::act::Actor* actor);
void setSandwormBodyContactNone(ksys::act::Actor* actor);

/// The actor owns the bone chain and the patch handle.
class Sandworm : public Enemy {
    SEAD_RTTI_OVERRIDE(Sandworm, Enemy)

private:
    ~Sandworm() override;

public:
    enum class TerrainUpdateType : s32 {
        Automatic,
        Bone,
        Actor,
    };

    void getBodyCenterPos(sead::Vector3f* out) override;
    void setGroundClothReactionActive(bool active);
    const sead::Vector3f& getLastGroundedPos() const { return mLastGroundedPos; }
    void setTargetPitch(f32 pitch) { mTargetPitch = pitch; }
    void setTargetModelOffsetY(f32 offset) {
        mTargetModelOffsetY = offset;
        mReverseVerticalSpeed = true;
    }
    void setTargetVerticalSpeed(f32 speed) {
        mTargetVerticalSpeed = speed;
        mReverseVerticalSpeed = true;
    }

    s32 getTerrainShape() const { return mTerrainShape; }
    void setTerrainShape(s32 shape) { mTerrainShape = shape; }
    void setTerrainUpdateType(TerrainUpdateType type) { mTerrainUpdateType = type; }

private:
    struct TransformHistory {
        sead::Buffer<sead::Matrix34f> matrices;
        sead::Buffer<f32> times;
        s32 write_index;
        f32 sample_time;
        f32 sample_interval;
        f32 elapsed_since_sample;
    };
    KSYS_CHECK_SIZE_NX150(TransformHistory, 0x30);

    struct ChainNode {
        ksys::act::BoneHandle handle;
        gsys::BoneAccessKeyEx bone;
        sead::Matrix34f bone_world_matrix;
        sead::Matrix34f follow_matrix;
        f32 rotation_weight;
    };
    KSYS_CHECK_SIZE_NX150(ChainNode, 0x148);

    struct BoneChain {
        ksys::act::Actor* owner;
        gsys::BoneAccessKeyEx base_bone;
        TransformHistory history;
        sead::Buffer<ChainNode> nodes;
        sead::Matrix34f rotation_offset;
        f32 node_chase_interval;
        sead::BitFlag8 flags;  // Bit 0 suspends following while still recording samples.
    };
    KSYS_CHECK_SIZE_NX150(BoneChain, 0xb8);

    s32 mBodyCollisionMode;
    s32 mSavedBodyCollisionMode;
    BoneChain mBoneChain;
    SandwormTerrainPatchHandle* mTerrainPatch;
    ksys::VFRValue mVerticalSpeed;
    f32 mModelOffsetY;
    f32 mModelOffsetZ;
    f32 mPitch;
    f32 mTargetPitch;
    f32 mTargetVerticalSpeed;
    f32 mTargetModelOffsetY;
    gsys::BoneAccessKeyEx mRootBone;
    gsys::BoneAccessKeyEx mGroundBone;
    sead::Random mRandom;
    bool mReverseVerticalSpeed;
    s32 mTerrainShape;
    TerrainUpdateType mTerrainUpdateType;
    sead::Vector3f mLastGroundedPos;
    ksys::phys::RigidBody* mBodyCenter;
};
KSYS_CHECK_SIZE_NX150(Sandworm, 0x1658);

}  // namespace uking::act
