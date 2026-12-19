#include "Game/Actor/AI/aiLOSFurthestHitPointFinder.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {
/// Distance within which the nav mesh face at the actor's position must be traversable.
constexpr f32 cNavMeshCheckDistance = 3.0f;
/// The number of retries after which the search for a target position is given up.
constexpr u8 cMaxNumRetries = 5;
/// Distance used by the nav mesh queries.
constexpr f32 cQueryDistance = 10.0f;
}  // namespace

LOSFurthestHitPointFinder::LOSFurthestHitPointFinder(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTargetPos(0.0f, 0.0f, 0.0f) {}

LOSFurthestHitPointFinder::~LOSFurthestHitPointFinder() = default;

bool LOSFurthestHitPointFinder::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. When the found position is compared against the actor's position,
// the two tolerance bounds of its z component are tested in the opposite order, the retry counter
// and the "position found" flag are written in the opposite order after the child change, and the
// write of the "position found" flag is shared between both branches instead of being emitted
// twice. The computed values and the control flow are identical.
void LOSFurthestHitPointFinder::enter_(ksys::act::ai::InlineParamPack* params) {
    mRetryCount = 0;

    const sead::Vector3f default_pos =
        mActor->getMtx().getTranslation() + mActor->getMtx().getBase(2);
    mTargetPos = default_pos;

    calcFurthestHitPoint(&mTargetPos);

    if (isTargetPosInvalid()) {
        // No point was found; fall back to the default position and retry in calc_.
        mTargetPos = default_pos;
        changeChildWithTargetPos("行動A");
        ++mRetryCount;
        mIsTargetPosFound = false;
        return;
    }

    changeChildWithTargetPos("行動A");
    mIsTargetPosFound = true;
}

// NON_MATCHING: codegen only. The position and the backwards direction temporaries are placed at
// swapped stack slots, the backwards direction is written to its slot one component at a time
// instead of in pairs, and the zero passed for the unused flag argument of the nav mesh check is
// materialised as a 32-bit value instead of a 64-bit one. The computed values, the call sequence
// and the control flow are identical.
void LOSFurthestHitPointFinder::calcFurthestHitPoint(sead::Vector3f* out) {
    if (!out)
        return;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return;

    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f pos;
    mtx.getTranslation(pos);
    if (uking::act::isNavMeshFaceTraversableAtPos(cNavMeshCheckDistance, 0, nav_mesh, &pos)) {
        if (*mOnlyCheckBehind_s) {
            sead::Vector3f dir;
            mtx.getBase(dir, 0);
            const sead::Vector3f behind_dir(-dir.x, -dir.y, -dir.z);
            uking::act::findLineOfSightPointAmongRotatedDirs(
                out, nav_mesh, dir, behind_dir, *mMaxNumCheck_s, *mCheckDistance_s, cQueryDistance);
        } else {
            sead::Vector3f dir;
            mtx.getBase(dir, 2);
            uking::act::findLineOfSightPointAmongRotatedDirsDefault(
                out, nav_mesh, dir, *mMaxNumCheck_s, *mCheckDistance_s, cQueryDistance);
        }
    } else {
        auto result = nav_mesh->queryNearestPosition(out, pos, cQueryDistance);
        if (!result.isValid())
            setFailed();
    }
}

// NON_MATCHING: codegen only. When the found position is compared against the actor's position
// (twice), the two tolerance bounds of its z component are tested in the opposite order and the
// temporary holding the difference of the x components is allocated to a different floating point
// register. The computed values and the control flow are identical.
void LOSFurthestHitPointFinder::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh || !nav_mesh->mHavokAI)
        return;

    if (!mIsTargetPosFound) {
        calcFurthestHitPoint(&mTargetPos);

        if (isTargetPosInvalid()) {
            ++mRetryCount;
            if (mRetryCount >= cMaxNumRetries) {
                setFailed();
                return;
            }
        } else {
            changeChildWithTargetPos("行動A");
            mIsTargetPosFound = true;
        }
    }

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (!child->isFinished() && !child->isFailed())
        return;

    if (child->isFailed()) {
        setFailed();
        return;
    }

    if (!isCurrentChild("行動A") || !*mUseActionB_s) {
        setFinished();
        return;
    }

    if (isTargetPosInvalid()) {
        // The point is unusable after all; restart with the default position and give up.
        mTargetPos = mActor->getMtx().getTranslation() + mActor->getMtx().getBase(2);
        changeChildWithTargetPos("行動A");
        setFailed();
        return;
    }

    changeChildWithTargetPos("行動B");
}

void LOSFurthestHitPointFinder::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LOSFurthestHitPointFinder::loadParams_() {
    getStaticParam(&mMaxNumCheck_s, "MaxNumCheck");
    getStaticParam(&mCheckDistance_s, "CheckDistance");
    getStaticParam(&mOnlyCheckBehind_s, "OnlyCheckBehind");
    getStaticParam(&mUseActionB_s, "UseActionB");
}

}  // namespace uking::ai
