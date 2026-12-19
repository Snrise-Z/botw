#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadRingBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actBoneHandleWithAccessKey.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::act {
class Actor;
}

namespace sead {
class Heap;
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

/// Pushes @a mtx onto the path unless it is identical to the matrix that was pushed last.
void dragonBodyPushPathMtx(sead::RingBuffer<sead::Matrix34f>& path, sead::Matrix34f mtx);

/// The body of a dragon: a chain of segments that are placed along a path. The three segments
/// that connect the body to the root bone, the head and the first spine bone are stored inline,
/// all remaining spine segments are allocated by init().
class DragonBody {
public:
    /// Number of segments in mSegments (the spine segments after "Spine_1").
    static constexpr s32 kNumSegments = 35;
    /// Number of matrices mPath can hold.
    static constexpr s32 kPathCapacity = 420;

    /// Bits of mFlags.
    enum Flag : u16 {
        /// init() has allocated the segment and path buffers.
        Initialised = 1 << 2,
        /// The bone handles have been registered with the actor.
        BonesBound = 1 << 3,
        /// mPath already holds valid matrices.
        PathValid = 1 << 4,
        /// The segment matrices have already been computed.
        SegmentMtxsValid = 1 << 5,
        /// The root matrix has to be used without a translation.
        IgnoreRootTrans = 1 << 6,
        /// The initial pose has already been computed.
        InitialPoseValid = 1 << 7,
        /// The bone handles have already been rebound.
        BonesUpToDate = 1 << 11,
    };

    /// Binds the body to @a actor, creates the segments and looks up their model bones.
    bool init(ksys::act::Actor* actor, sead::Heap* heap);

    /// Copies the pose state of @a other into this body.
    void copyStateFrom(const DragonBody& other);

    /// Registers the segment bone handles with the actor and sets the base matrix.
    void bindBones();

    /// Sets the matrix the body is placed with. Falls back to the identity matrix for NaN input.
    void setBaseMtx(const sead::Matrix34f& mtx);

    /// Updates the root, head and segment matrices from the base matrix.
    void resetSegmentMtxs();

    /// Places the segments along the path and updates their matrices.
    void syncSegmentMtxs();

    /// Returns the matrix the body is placed with.
    const sead::Matrix34f& getBaseMtx() const { return mBaseMtx; }

    /// Sets the distance between two consecutive segments.
    void setSegmentSpacing(f32 spacing);

private:
    /// The actor the body belongs to; also provides the model the segments are bound to.
    /* 0x000 */ ksys::act::Actor* mActor = nullptr;
    /// Matrices of the path the segments are placed along.
    /* 0x008 */ sead::RingBuffer<sead::Matrix34f> mPath;
    /// Matrix the body is placed with (see setBaseMtx()).
    /* 0x020 */ sead::Matrix34f mBaseMtx;
    /// mBaseMtx multiplied with the root segment's local matrix. Used for the head segment.
    /* 0x050 */ sead::Matrix34f mRootMtx;
    /// Phase of the body's wave motion.
    /* 0x080 */ f32 mWavePhase = 0;
    /// mBaseMtx multiplied with the root segment's local matrix.
    /* 0x084 */ sead::Matrix34f mBodyMtx;
    /// Segment bound to the "Skl_Root" bone.
    /* 0x0b8 */ DragonBodySegment mRootSegment;
    /// Segment bound to the "Head" bone.
    /* 0x338 */ DragonBodySegment mHeadSegment;
    /// Translation of the head segment and of the body matrix the head pose is blended from.
    /* 0x5b8 */ sead::Vector3f mBlendHeadTrans;
    /* 0x5c4 */ sead::Vector3f mBlendBodyTrans;
    /// Segment bound to the "Spine_1" bone.
    /* 0x5d0 */ DragonBodySegment mSpineSegment;
    /// Segments bound to the "Spine_2" ... "Spine_35" bones.
    /* 0x850 */ sead::Buffer<DragonBodySegment> mSegments;
    /// Rotation built from an axis and an angle; the translation is always zero.
    /* 0x860 */ sead::Matrix34f mRotationMtx;
    /// Distance between two consecutive segments.
    /* 0x890 */ f32 mSegmentSpacing = 0;
    /// Blend of the straight pose that straightens the body along the direction it is facing.
    /* 0x894 */ f32 mStraightPoseBlend = 0;
    /// Angle that is applied to each segment of the straight pose.
    /* 0x898 */ f32 mStraightPoseStep = 0;
    /// How much a segment's position is smoothed towards its neighbours.
    /* 0x89c */ f32 mSegmentSmoothRatio = 0;
    /// How much a segment's position is smoothed towards the path.
    /* 0x8a0 */ f32 mPathSmoothRatio = 0;
    /* 0x8a4 */ f32 mHeadTransSmoothRate = 0;
    /* 0x8a8 */ f32 mBodyTransSmoothRate = 0;
    /// How much of the head translation is blended in.
    /* 0x8ac */ f32 mHeadTransBlend = 0;
    /* 0x8b0 */ u8 _8b0[4];
    /// Timer of the pose blend.
    /* 0x8b4 */ f32 mPoseBlendTimer = 0;
    /// How much the segment matrices are blended towards their target.
    /* 0x8b8 */ f32 mSegmentMtxBlend = 0;
    /* 0x8bc */ u8 _8bc[0x74];
    /// Bits of Flag.
    /* 0x930 */ u16 mFlags = 0;
    /* 0x932 */ u8 _932[6];
};
KSYS_CHECK_SIZE_NX150(DragonBody, 0x938);

}  // namespace uking::act
