#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actBoneHandleWithAccessKey.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace uking::act {

/// The smallest part of a dragon's body: a bone handle plus the state of the pose that is
/// blended into the bone the handle points at.
class DragonBodySegment : public BoneHandleWithAccessKey {
public:
    DragonBodySegment() { mApplyToChildren = true; }
    ~DragonBodySegment() override;

    /// Applies the segment's pose to the bone of @a model that the segment was bound to.
    virtual void applyToModel(gsys::Model* model);

    /// The bone whose matrix the segment follows.
    const gsys::BoneAccessKey& getBoneKey() const { return mBoneKey.getKey(); }

    /// Returns whether the segment's bone was found in the model.
    bool isBoneKeyValid() const { return mBoneKey.isValid(); }

private:
    friend class DragonBody;

    /// Local matrix and scale of the bone, as read back from the model.
    /* 0x09c */ sead::Matrix34f mBoneLocalMtx = sead::Matrix34f::ident;
    /* 0x0cc */ sead::Vector3f mBoneLocalScale = sead::Vector3f::ones;
    /// Pose that is blended from mBlendFromMtx to mBlendToMtx by mBlendTimer.
    /* 0x0d8 */ sead::Matrix34f mPoseMtx = sead::Matrix34f::ident;
    /* 0x108 */ sead::Matrix34f mBlendFromMtx = sead::Matrix34f::ident;
    /* 0x138 */ sead::Matrix34f mBlendToMtx = sead::Matrix34f::ident;
    /// Blend time of the pose and the progress through it.
    /* 0x168 */ f32 mBlendDuration = 1.0f;
    /* 0x16c */ f32 mBlendTimer = 1.0f;
    /// Handle the segment uses to look up its bone in the model.
    /* 0x170 */ gsys::BoneAccessKeyEx mBoneKey;
    /// World matrix of the bone, and the copy of it that the segment's pose is applied to.
    /* 0x1a8 */ sead::Matrix34f mWorldMtx;
    /* 0x1d8 */ sead::Matrix34f mWorldMtxCopy;
    /// World matrix that was read back from the model bone.
    /* 0x208 */ sead::Matrix34f mModelWorldMtx;
    /// Direction and up vector the segment's matrix is built from.
    /* 0x238 */ sead::Vector3f mDir;
    /* 0x244 */ sead::Vector3f mUp;
    /// Position on the path, and the spacing offset applied to it.
    /* 0x250 */ sead::Vector3f mPathPos;
    /* 0x25c */ sead::Vector3f mOffset;
    /// Position of the segment and the up vector used to build its matrix.
    /* 0x268 */ sead::Vector3f mPos;
    /* 0x274 */ sead::Vector3f mPosUp;
};
KSYS_CHECK_SIZE_NX150(DragonBodySegment, 0x280);

}  // namespace uking::act
