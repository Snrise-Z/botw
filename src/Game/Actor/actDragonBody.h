#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadRingBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actDragonBodySegment.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace sead {
class Heap;
}

namespace uking::act {

// NON_MATCHING: the size check short-circuit is laid out differently, which only changes
// branch encodings and register assignment; the logic is the same.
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
