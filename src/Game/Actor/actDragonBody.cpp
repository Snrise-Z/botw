#include "Game/Actor/actDragonBody.h"

#include <basis/seadNew.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

namespace {

/// Returns whether any element of @a mtx is NaN.
bool isNan(const sead::Matrix34f& mtx) {
    return sead::Mathf::isNan(mtx.m[0][0]) || sead::Mathf::isNan(mtx.m[0][1]) ||
           sead::Mathf::isNan(mtx.m[0][2]) || sead::Mathf::isNan(mtx.m[0][3]) ||
           sead::Mathf::isNan(mtx.m[1][0]) || sead::Mathf::isNan(mtx.m[1][1]) ||
           sead::Mathf::isNan(mtx.m[1][2]) || sead::Mathf::isNan(mtx.m[1][3]) ||
           sead::Mathf::isNan(mtx.m[2][0]) || sead::Mathf::isNan(mtx.m[2][1]) ||
           sead::Mathf::isNan(mtx.m[2][2]) || sead::Mathf::isNan(mtx.m[2][3]);
}

/// Copies the local pose of the bone @a key refers to from @a src_model to @a dst_model.
void copyBoneLocalPose(const gsys::Model* src_model, gsys::Model* dst_model,
                       const gsys::BoneAccessKey& key) {
    sead::Matrix34f mtx;
    sead::Vector3f scale;
    src_model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&mtx, &scale,
                                                                                key.bone_index);
    dst_model->setBoneLocalMatrix(key, mtx, scale);
}

}  // namespace

// NON_MATCHING: the short-circuit on the size check is laid out differently, so the branch
// encodings and the register assignment of the comparisons differ; the logic is the same.
void dragonBodyPushPathMtx(sead::RingBuffer<sead::Matrix34f>& path, sead::Matrix34f mtx) {
    if (path.size() < 1 || path.back() != mtx)
        path.forcePushBack(mtx);
}

// NON_MATCHING: the two "1.0f" members of DragonBodySegment are stored with one wider store
// instead of two, and the segment flag store is scheduled after instead of before the bone key
// constructor call; the constructed segments are identical.
bool DragonBody::init(ksys::act::Actor* actor, sead::Heap* heap) {
    if (mFlags & Initialised)
        return false;

    // Names of the bones the spine segments are bound to. The last bone does not exist.
    const sead::SafeString spine_name("Spine_1");
    const sead::SafeString spine_bone_names[kNumSegments] = {
        "Spine_2",  "Spine_3",  "Spine_4",  "Spine_5",  "Spine_6",  "Spine_7",  "Spine_8",
        "Spine_9",  "Spine_10", "Spine_11", "Spine_12", "Spine_13", "Spine_14", "Spine_15",
        "Spine_16", "Spine_17", "Spine_18", "Spine_19", "Spine_20", "Spine_21", "Spine_22",
        "Spine_23", "Spine_24", "Spine_25", "Spine_26", "Spine_27", "Spine_28", "Spine_29",
        "Spine_30", "Spine_31", "Spine_32", "Spine_33", "Spine_34", "Spine_35", "",
    };

    mActor = actor;

    if (auto* segments = new (heap, 8, std::nothrow) DragonBodySegment[kNumSegments])
        mSegments = sead::Buffer<DragonBodySegment>(kNumSegments, segments);

    if (!mSegments.getBufferPtr())
        return false;

    gsys::Model* model = actor->getModel();
    if (!model)
        return false;

    if (mRootSegment.mBoneKey.search(model, "Skl_Root")) {
        setBoneHandleNameMaybe(&mRootSegment, "Skl_Root");
        mRootSegment.mWorldMtx.makeIdentity();
    }

    setBaseMtx(sead::Matrix34f::ident);

    if (mHeadSegment.mBoneKey.search(model, "Head")) {
        setBoneHandleNameMaybe(&mHeadSegment, "Head");
        mHeadSegment.mWorldMtx.makeIdentity();
    }

    if (mSpineSegment.mBoneKey.search(model, spine_name)) {
        setBoneHandleNameMaybe(&mSpineSegment, spine_name);
        mSpineSegment.mWorldMtx.makeIdentity();
    }

    for (s32 i = 0; i < kNumSegments; ++i) {
        if (mSegments[i].mBoneKey.search(model, spine_bone_names[i])) {
            setBoneHandleNameMaybe(&mSegments[i], spine_bone_names[i]);
            mSegments[i].mWorldMtx.makeIdentity();
        }
    }

    resetSegmentMtxs();

    if (auto* path = new (heap, 8, std::nothrow) sead::Matrix34f[kPathCapacity]) {
        mPath.setBuffer(kPathCapacity, path);
        mFlags |= Initialised;
        return true;
    }

    return false;
}

// NON_MATCHING: the reverse segment loop keeps the trip count and the element index in separate
// registers instead of in a single decremented counter, which only changes register assignment
// and the loop branch encoding.
void DragonBody::bindBones() {
    if (mFlags & BonesBound)
        return;

    if (!mActor->getModel())
        return;

    const s32 num = mSegments.size();
    for (s32 i = num; i != 0; --i) {
        DragonBodySegment& segment = mSegments[i - 1];
        if (segment.isBoneKeyValid() && !segment.mBoneKey.getName().isEmpty())
            mActor->boneHandleStuff(&segment, false);
        else
            segment.mWorldMtx = sead::Matrix34f::ident;
    }

    if (mSpineSegment.isBoneKeyValid())
        mActor->boneHandleStuff(&mSpineSegment, false);
    if (mHeadSegment.isBoneKeyValid())
        mActor->boneHandleStuff(&mHeadSegment, false);
    if (mRootSegment.isBoneKeyValid())
        mActor->boneHandleStuff(&mRootSegment, false);

    // Without a translation, the body is placed with the actor's matrix.
    if (mBaseMtx.m[0][3] == 0.0f && mBaseMtx.m[1][3] == 0.0f && mBaseMtx.m[2][3] == 0.0f)
        mBaseMtx = mActor->getMtx();

    mFlags |= BonesBound;
}

void DragonBody::setBaseMtx(const sead::Matrix34f& mtx) {
    mBaseMtx = mtx;
    if (isNan(mBaseMtx))
        mBaseMtx.makeIdentity();
}

// NON_MATCHING: the loop that copies the path matrices indexes the source ring buffer with a
// plain counter instead of the two counters the original builds, which only changes register
// assignment and branch encodings; the copied elements are the same.
void DragonBody::copyStateFrom(const DragonBody& other) {
    mPath.clear();

    for (s32 i = 0; i < other.mPath.size(); ++i)
        dragonBodyPushPathMtx(mPath, other.mPath[i]);

    mBaseMtx = other.mBaseMtx;
    mRootMtx = other.mRootMtx;
    mBodyMtx = other.mBodyMtx;
    mWavePhase = other.mWavePhase;
    mStraightPoseBlend = other.mStraightPoseBlend;
    mStraightPoseStep = other.mStraightPoseStep;
    mSegmentSmoothRatio = other.mSegmentSmoothRatio;
    mPathSmoothRatio = other.mPathSmoothRatio;
    mSegmentMtxBlend = other.mSegmentMtxBlend;
    mFlags = static_cast<u16>((mFlags & ~IgnoreRootTrans) | (other.mFlags & IgnoreRootTrans));

    const gsys::Model* src_model = other.mActor->getModel();
    gsys::Model* dst_model = mActor->getModel();
    copyBoneLocalPose(src_model, dst_model, mSpineSegment.getBoneKey());
    copyBoneLocalPose(src_model, dst_model, mHeadSegment.getBoneKey());
    copyBoneLocalPose(src_model, dst_model, mRootSegment.getBoneKey());

    // Root segment.
    mRootSegment.mModelWorldMtx = other.mRootSegment.mModelWorldMtx;
    mRootSegment.mDir = other.mRootSegment.mDir;
    mRootSegment.mUp = other.mRootSegment.mUp;
    mRootSegment.mPathPos = other.mRootSegment.mPathPos;
    mRootSegment.mOffset = other.mRootSegment.mOffset;
    mRootSegment.mPos = other.mRootSegment.mPos;
    mRootSegment.mPosUp = other.mRootSegment.mPosUp;
    mRootSegment.mWorldMtx = other.mRootSegment.mWorldMtx;
    mRootSegment.mBoneLocalMtx = other.mRootSegment.mBoneLocalMtx;
    mRootSegment.mBoneLocalScale = other.mRootSegment.mBoneLocalScale;
    mRootSegment.mMtx = other.mRootSegment.mWorldMtx;

    // Head segment.
    mHeadSegment.mModelWorldMtx = other.mHeadSegment.mModelWorldMtx;
    mHeadSegment.mDir = other.mHeadSegment.mDir;
    mHeadSegment.mUp = other.mHeadSegment.mUp;
    mHeadSegment.mPathPos = other.mHeadSegment.mPathPos;
    mHeadSegment.mOffset = other.mHeadSegment.mOffset;
    mHeadSegment.mPos = other.mHeadSegment.mPos;
    mHeadSegment.mPosUp = other.mHeadSegment.mPosUp;
    mHeadSegment.mWorldMtx = other.mHeadSegment.mWorldMtx;
    mHeadSegment.mBoneLocalMtx = other.mHeadSegment.mBoneLocalMtx;
    mHeadSegment.mBoneLocalScale = other.mHeadSegment.mBoneLocalScale;
    mHeadSegment.mMtx = other.mHeadSegment.mWorldMtx;

    // Spine segment.
    mSpineSegment.mModelWorldMtx = other.mSpineSegment.mModelWorldMtx;
    mSpineSegment.mDir = other.mSpineSegment.mDir;
    mSpineSegment.mUp = other.mSpineSegment.mUp;
    mSpineSegment.mPathPos = other.mSpineSegment.mPathPos;
    mSpineSegment.mOffset = other.mSpineSegment.mOffset;
    mSpineSegment.mPos = other.mSpineSegment.mPos;
    mSpineSegment.mPosUp = other.mSpineSegment.mPosUp;
    mSpineSegment.mWorldMtx = other.mSpineSegment.mWorldMtx;
    mSpineSegment.mBoneLocalMtx = other.mSpineSegment.mBoneLocalMtx;
    mSpineSegment.mBoneLocalScale = other.mSpineSegment.mBoneLocalScale;
    mSpineSegment.mMtx = other.mSpineSegment.mWorldMtx;

    // Remaining spine segments.
    const s32 num = mSegments.size();
    if (num >= 1) {
        for (s32 i = 0; i < num; ++i) {
            DragonBodySegment& segment = mSegments[i];
            const DragonBodySegment& src = other.mSegments[i];

            segment.mModelWorldMtx = src.mModelWorldMtx;
            segment.mDir = src.mDir;
            segment.mUp = src.mUp;
            segment.mPathPos = src.mPathPos;
            segment.mOffset = src.mOffset;
            segment.mPos = src.mPos;
            segment.mPosUp = src.mPosUp;
            segment.mWorldMtx = src.mWorldMtx;
            segment.mBoneLocalMtx = src.mBoneLocalMtx;
            segment.mBoneLocalScale = src.mBoneLocalScale;
            segment.mMtx = src.mWorldMtx;
        }
    }

    if (!(mFlags & BonesBound)) {
        bindBones();
    }

    if (mFlags & BonesBound) {
        mRootSegment.mMtx = mRootSegment.mWorldMtx;
        mHeadSegment.mMtx = mHeadSegment.mWorldMtx;
        mSpineSegment.mMtx = mSpineSegment.mWorldMtx;

        for (s32 i = 0; i < mSegments.size(); ++i) {
            DragonBodySegment& segment = mSegments[i];
            segment.mMtx = segment.mWorldMtx;
        }
    }

    mFlags |= PathValid | SegmentMtxsValid | InitialPoseValid | BonesUpToDate;
}

}  // namespace uking::act
