#include "Game/Actor/AI/aiEnemyEscapeMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

namespace {

/// The nav-mesh edge vertices are moved along the edge direction by this offset so that the
/// candidate stays close to the queried position: edges closer than cMaxEdgeOffsetDist are moved
/// by the smaller offset, the others by the larger one.
constexpr f32 cMinEdgeOffsetDist = 0.45f;
constexpr f32 cMaxEdgeOffsetDist = 1.5f;
/// Extra offset applied to the vertices of boundary edges, which have no adjacent face.
constexpr f32 cBoundaryEdgeOffsetDist = 2.0f;
/// Cosine of the largest angle (150 degrees) between the escape direction and the direction from
/// the actor to a vertex for the vertex to be considered a valid escape candidate.
constexpr f32 cMinEscapeDirDot = -0.8660254f;

}  // namespace

EnemyEscapeMove::EnemyEscapeMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyEscapeMove::~EnemyEscapeMove() = default;

bool EnemyEscapeMove::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

void EnemyEscapeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyEscapeMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyEscapeMove::loadParams_() {
    if (mActor->getParam()) {
        getDynamicParam(&mTargetPos_d, "TargetPos");
        getStaticParam(&mBehindCheckDist_s, "BehindCheckDist");
    }
}

// NON_MATCHING: Clang prepares the null hit position and the second -1.0f argument of the
// nav-mesh query in the opposite order.
bool EnemyEscapeMove::isEscapePosReachable(sead::Vector3f* out) const {
    auto* actor = mActor;
    sead::Vector3f forward;
    actor->getMtx().getBase(forward, 2);
    forward.normalize();

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    auto away = pos - *mTargetPos_d;
    away.y = 0.0f;
    away.normalize();
    if (forward.dot(away) < sead::Mathf::cos(sead::Mathf::deg2rad(60.0f)))
        return false;

    *out = pos;
    *out += forward * *mBehindCheckDist_s;
    return uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, actor, *out,
                                                                  nullptr, -1);
}

// NON_MATCHING: pure codegen difference. The original spills two more intermediate values to the
// stack (the escape direction's y component and one vertex direction's z component) and therefore
// has a frame that is sixteen bytes larger; the float registers are assigned differently and the
// candidate position is copied with two loads instead of three. The edge geometry, the
// comparisons, the collected candidates and the return values are identical.
bool EnemyEscapeMove::NavMeshEdgeCallback::invoke(const ksys::phys::NavMeshEdge& edge) {
    sead::Vector3f vertex0;
    sead::Vector3f vertex1;
    sead::Vector3f closest;
    sead::Vector3f direction;
    f32 distance;
    sead::Vector3f normal;
    ksys::phys::getNavMeshEdgeGeometry(edge, &vertex0, &vertex1, &closest, &direction, &distance,
                                       &normal, nullptr);

    f32 offset_dist = cMaxEdgeOffsetDist;
    if (distance <= cMaxEdgeOffsetDist)
        offset_dist = cMinEdgeOffsetDist;
    vertex0 -= direction * offset_dist;
    vertex1 -= direction * offset_dist;

    if (edge.mEdge->mOppositeFaceIndex == -1) {
        vertex0 += normal * cBoundaryEdgeOffsetDist;
        vertex1 += normal * cBoundaryEdgeOffsetDist;
    }

    sead::Vector3f dir0 = vertex0 - mPosition;
    dir0.y = 0.0f;
    const f32 dist0 = dir0.normalize();

    sead::Vector3f dir1 = vertex1 - mPosition;
    dir1.y = 0.0f;
    const f32 dist1 = dir1.normalize();

    const f32 target_dist0 = sead::Mathf::sqrt(ksys::util::sqXZDistance(mTargetPosition, vertex0));
    const f32 target_dist1 = sead::Mathf::sqrt(ksys::util::sqXZDistance(mTargetPosition, vertex1));

    if (mList->isFull())
        return true;

    const f32 dot0 = dir0.dot(mEscapeDir);
    if (dot0 > cMinEscapeDirDot && dist0 > mMinDistance && target_dist0 >= mMinDistance) {
        auto* candidate = mList->alloc();
        candidate->mPosition = vertex0;
        candidate->mEscapeDirDot = dot0;
        mList->pushBack(candidate);
    }

    if (mList->isFull())
        return true;

    const f32 dot1 = dir1.dot(mEscapeDir);
    if (dot1 > cMinEscapeDirDot && dist1 > mMinDistance && target_dist1 >= mMinDistance) {
        auto* candidate = mList->alloc();
        candidate->mPosition = vertex1;
        candidate->mEscapeDirDot = dot1;
        mList->pushBack(candidate);
    }

    return false;
}

}  // namespace uking::ai
