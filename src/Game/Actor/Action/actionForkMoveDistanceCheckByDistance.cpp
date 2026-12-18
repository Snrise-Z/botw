#include "Game/Actor/Action/actionForkMoveDistanceCheckByDistance.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkMoveDistanceCheckByDistance::ForkMoveDistanceCheckByDistance(const InitArg& arg) : Fork(arg) {}

ForkMoveDistanceCheckByDistance::~ForkMoveDistanceCheckByDistance() = default;

bool ForkMoveDistanceCheckByDistance::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkMoveDistanceCheckByDistance::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    getActor()->getMtx().getTranslation(mStartPos);
}

void ForkMoveDistanceCheckByDistance::leave_() {
    Fork::leave_();
}

void ForkMoveDistanceCheckByDistance::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mIsCheckOnlyXZ_s, "IsCheckOnlyXZ");
}

// NON_MATCHING: the original keeps the actor's Z coordinate in an integer register and converts it
// to a float inside each branch, which costs two extra conversion moves; ours keeps it directly in
// a float register. The arithmetic, the branches and the calls are identical.
void ForkMoveDistanceCheckByDistance::calc_() {
    Fork::calc_();

    const sead::Vector3f pos = getActor()->getMtx().getTranslation();
    const f32 dx = mStartPos.x - pos.x;
    f32 dist;
    if (*mIsCheckOnlyXZ_s) {
        const f32 dz = mStartPos.z - pos.z;
        dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    } else {
        const f32 dy = mStartPos.y - pos.y;
        const f32 dz = mStartPos.z - pos.z;
        dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
    }

    if (dist >= getDistanceThreshold())
        setEndState();
}

f32 ForkMoveDistanceCheckByDistance::getDistanceThreshold() const {
    return 0.0f;
}

}  // namespace uking::action
