#include "Game/EnemyHideMgr.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(EnemyHideMgr)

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
        HidePointList* list = mList;
        if (!list->isFull()) {
            HidePoint* hide = list->alloc();
            hide->mPosition = point;
            list->pushBack(hide);
        }
    }

    return mList->isFull();
}

}  // namespace uking
