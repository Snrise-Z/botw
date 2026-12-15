#include "Game/EnemyHideMgr.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking {

/// Distance within which two hide positions are considered to overlap.
static constexpr f32 cHidePositionOverlapDistance = 0.6f;

/// Cosine of the maximum angle between a hide position and the target for it to be considered a
/// good hiding spot.
static constexpr f32 cHideCandidateMaxAngleCos = 0.42261824f;

SEAD_SINGLETON_DISPOSER_IMPL(EnemyHideMgr)

// NON_MATCHING: only the order in which the member initialisation stores are scheduled differs;
// the logic and the resulting object layout are identical.
EnemyHideMgr::EnemyHideMgr() {}

EnemyHideMgr::~EnemyHideMgr() {}

EnemyHideMgr::NavMeshSegmentQuery::NavMeshSegmentQuery() : mPosition(sead::Vector3f::zero) {}

EnemyHideMgr::NavMeshSegmentQuery::~NavMeshSegmentQuery() = default;

// NON_MATCHING: equivalent codegen. Register allocation and instruction scheduling differ; the
// original recomputes the negated dot product instead of reusing it, copies the position with a
// wider load/store pair, and uses an equivalent comparison form for the side test.
bool EnemyHideMgr::NavMeshEdgeCallback::invoke(const ksys::phys::NavMeshEdge& edge) {
    if (edge.mEdge->mOppositeFaceIndex != -1)
        return false;

    sead::Vector3f vertex0;
    sead::Vector3f vertex1;
    sead::Vector3f point;
    sead::Vector3f direction;
    f32 distance;
    sead::Vector3f normal;
    ksys::phys::getNavMeshEdgeGeometry(edge, &vertex0, &vertex1, &point, &direction, &distance,
                                       &normal, nullptr);

    sead::Vector3f dir = mTargetPosition - point;
    dir.y = 0.0f;
    dir.normalize();

    const f32 threshold =
        mNavMeshCharacter->getSearchRadius() * mNavMeshCharacter->getSearchRadiusScale() * 1.3f;
    if (distance <= threshold)
        return false;

    const f32 facing = dir.dot(normal);
    if (facing >= 0.0f)
        return false;
    if (facing > -0.76604444f)
        return false;

    point += normal * 3.0f;

    if (facing >= -0.9396926f) {
        const f32 side = dir.x * normal.z - dir.z * normal.x;
        const sead::Vector3f offset = direction * 0.5f;
        if (side >= 0.0f)
            point += offset;
        else
            point -= offset;
    }

    sead::Vector3f delta = mPosition - point;
    if (delta.length() >= 1.0f) {
        FixedHideList<HidePoint, 100>* list = mList;
        if (!list->isFull()) {
            HidePoint* hide = list->alloc();
            hide->mPosition = point;
            list->pushBack(hide);
        }
    }

    return mList->isFull();
}

void EnemyHideMgr::clearAllLists() {
    clearAllListsImpl();
}

void EnemyHideMgr::clearAllLists2() {
    clearAllListsImpl();
}

void EnemyHideMgr::nullsub() {}

// NON_MATCHING: register allocation and instruction scheduling differ; the logic is identical.
void EnemyHideMgr::classifyHideCandidates(ksys::act::Actor* actor) {
    mHideCandidates.clear();
    mFarPoints.clear();
    mGroundPoints.clear();

    if (!actor)
        return;

    const sead::Vector3f* target_pos = ai::getEnemyTargetPos(actor);
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

    sead::Vector3f actor_to_target = actor_pos - *target_pos;
    actor_to_target.y = 0.0f;
    actor_to_target.normalize();

    sead::Vector3f target_to_actor = *target_pos - actor_pos;
    target_to_actor.y = 0.0f;
    target_to_actor.normalize();

    for (sead::ListNode* node = mCandidatePoints.begin(); node != mCandidatePoints.end();
         node = node->next()) {
        HidePoint* candidate = FixedHideList<HidePoint, 100>::getNode(node);
        const sead::Vector3f position = candidate->mPosition;

        sead::Vector3f ray_start = position;
        ray_start.y += 0.5f;
        sead::Vector3f ray_end = ray_start;
        ray_end.y -= 1.0f;
        if (!raycastGroundMaybe(ray_start, ray_end, 0, nullptr, nullptr))
            continue;

        sead::Vector3f from_target = position - *target_pos;
        from_target.y = 0.0f;
        from_target.normalize();
        if (actor_to_target.dot(from_target) < 0.0f)
            continue;

        sead::Vector3f from_actor = position - actor_pos;
        from_actor.y = 0.0f;
        from_actor.normalize();
        const f32 facing = target_to_actor.dot(from_actor);

        if (facing > cHideCandidateMaxAngleCos && facing <= 1.0f && !mHideCandidates.isFull()) {
            HideCandidate* candidate_node = mHideCandidates.alloc();
            candidate_node->mPosition = position;
            candidate_node->mTargetPosition = actor_pos;
            mHideCandidates.pushBack(candidate_node);
        } else if (facing <= 0.0f && !mFarPoints.isFull()) {
            HidePoint* point = mFarPoints.alloc();
            point->mPosition = position;
            mFarPoints.pushBack(point);
        }

        if (mGroundPoints.isFull())
            return;

        HidePoint* ground = mGroundPoints.alloc();
        ground->mPosition = position;
        mGroundPoints.pushBack(ground);

        if (mGroundPoints.isFull())
            return;
        if (!mHideCandidates.isFull())
            continue;
        if (mFarPoints.isFull())
            return;
    }
}

// NON_MATCHING: register allocation and instruction scheduling differ and the compiler keeps the
// reservation-overlap test in a boolean instead of branching out of the loop; the logic is
// identical.
s32 EnemyHideMgr::collectFreeHidePositions(ksys::act::Actor* actor,
                                           ksys::phys::NavMeshCharacter* chara,
                                           HidePointList* candidate_list, HidePointList* out_list,
                                           f32 radius) {
    lockLists();

    s32 result = 0;
    if (chara && !mReservedPositions.isFull()) {
        queryHideCandidatePoints(actor, chara, candidate_list, radius);
        if (!mCandidatePoints.isEmpty()) {
            classifyHideCandidates(actor);

            bool has_reserved = false;
            sead::Vector3f reserved_pos;
            for (sead::ListNode* node = mReservedPositions.begin();
                 node != mReservedPositions.end(); node = node->next()) {
                ReservedHidePosition* reserved =
                    FixedHideList<ReservedHidePosition, 16>::getNode(node);
                if (reserved->mLink.hasProcById(actor)) {
                    reserved_pos = reserved->mPosition;
                    has_reserved = true;
                    break;
                }
            }

            for (sead::ListNode* node = mGroundPoints.begin(); node != mGroundPoints.end();
                 node = node->next()) {
                HidePoint* point = FixedHideList<HidePoint, 15>::getNode(node);

                bool blocked = false;
                for (sead::ListNode* reserved_node = mReservedPositions.begin();
                     reserved_node != mReservedPositions.end();
                     reserved_node = reserved_node->next()) {
                    ReservedHidePosition* reserved =
                        FixedHideList<ReservedHidePosition, 16>::getNode(reserved_node);
                    if (reserved->mLink.hasProcById(actor))
                        continue;
                    if ((point->mPosition - reserved->mPosition).length() >
                        cHidePositionOverlapDistance)
                        continue;
                    blocked = true;
                    break;
                }
                if (blocked)
                    continue;

                if (has_reserved) {
                    if ((point->mPosition - reserved_pos).length() <=
                        cHidePositionOverlapDistance) {
                        out_list->clear();
                        if (!out_list->isFull()) {
                            HidePoint* out_node = out_list->alloc();
                            out_node->mPosition = point->mPosition;
                            out_list->pushBack(out_node);
                        }
                        break;
                    }
                }

                if (!out_list->isFull()) {
                    HidePoint* out_node = out_list->alloc();
                    out_node->mPosition = point->mPosition;
                    out_list->pushBack(out_node);
                }

                if (out_list->isFull())
                    break;
            }

            result = out_list->isEmpty() ? 0 : 2;
        }
    }

    unlockLists();
    return result;
}

// NON_MATCHING: register allocation and instruction scheduling differ; the logic is identical.
void EnemyHideMgr::queryHideCandidatePoints(ksys::act::Actor* actor,
                                            ksys::phys::NavMeshCharacter* chara,
                                            HidePointList* candidate_list, f32 radius) {
    if (!actor || !chara)
        return;

    const sead::Vector3f* target_pos = ai::getEnemyTargetPos(actor);
    const sead::Vector3f target_pos_copy = *target_pos;

    mCandidatePoints.clear();

    const f32 squared_radius = radius * radius;
    const f32 y_extent = sead::Mathf::sqrt(squared_radius + squared_radius) * 0.32004037f;

    for (sead::ListNode* node = candidate_list->begin(); node != candidate_list->end();
         node = node->next()) {
        HidePoint* candidate = HidePointList::getNode(node);
        const sead::Vector3f position = candidate->mPosition;

        const sead::Vector3f box_min(position.x - radius, position.y - y_extent,
                                     position.z - radius);
        const sead::Vector3f box_max(position.x + radius, position.y + y_extent,
                                     position.z + radius);
        const sead::BoundBox3f box(box_min, box_max);

        if (!chara->mHavokAI)
            continue;

        NavMeshEdgeCallback callback;
        callback.mList = &mCandidatePoints;
        callback.mNavMeshCharacter = chara;
        callback.mPosition = actor->getMtx().getTranslation();
        callback.mTargetPosition = target_pos_copy;

        executeNavMeshEdgeQuery(chara->mHavokAI, callback, box);
    }
}

// NON_MATCHING: register allocation and instruction scheduling differ; the end of the reserved
// position list is kept in a different register and the position list node is reloaded rather than
// reused. The logic is identical.
bool EnemyHideMgr::reserveHidePosition(ksys::act::Actor* actor, const sead::Vector3f& position) {
    lockLists();

    for (sead::ListNode* node = mReservedPositions.begin(); node != mReservedPositions.end();
         node = node->next()) {
        ReservedHidePosition* reserved = FixedHideList<ReservedHidePosition, 16>::getNode(node);
        const f32 distance = (position - reserved->mPosition).length();
        if (reserved->mLink.hasProcById(actor))
            continue;
        if (distance <= cHidePositionOverlapDistance) {
            unlockLists();
            return false;
        }
    }

    if (!mReservedPositions.isFull()) {
        // The reserved positions are stored in a raw buffer, so the link and the position have to
        // be constructed in place.
        ReservedHidePosition* node = mReservedPositions.alloc();
        new (&node->mLink) ksys::act::BaseProcLink;
        new (&node->mPosition) sead::Vector3f(position);
        node->mLink.acquire(actor, false);
        mReservedPositions.pushBack(node);
    }

    unlockLists();
    return true;
}

// NON_MATCHING: the loop is rotated and the reservation test branches are emitted with the
// opposite polarity; register allocation differs. The logic is identical.
void EnemyHideMgr::releaseHidePosition(ksys::act::Actor* actor) {
    lockLists();

    for (sead::ListNode* node = mReservedPositions.begin(); node != mReservedPositions.end();
         node = node->next()) {
        ReservedHidePosition* reserved = FixedHideList<ReservedHidePosition, 16>::getNode(node);
        if (reserved->mLink.hasProcById(actor) || !reserved->mLink.hasProc()) {
            mReservedPositions.eraseAndFree(reserved);
            break;
        }
    }

    unlockLists();
}

}  // namespace uking
