#include "Game/Actor/AI/aiIsStalfosPartsInRangeFilter.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

// NON_MATCHING: the result is tracked in a different register and the actor-acquisition failure
// path is laid out differently; the comparisons and the returned value are identical.
bool IsStalfosPartsInRangeFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    if (!ksys::act::isStalfosParts(&source->getTargetLink()))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
        return false;

    const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
    if (sead::Mathf::abs(mCenter.y - pos.y) > mHeightRange)
        return false;

    if (sead::Mathf::square(mCenter.x - pos.x) + sead::Mathf::square(mCenter.z - pos.z) > mRangeSq)
        return false;

    return sead::Mathf::square(mHomePos.x - pos.x) + sead::Mathf::square(mHomePos.z - pos.z) <=
           mHomeRangeSq;
}

// NON_MATCHING: the actor's position is copied with a wider load/store pair instead of component
// by component, and the squares are scheduled before the copy; the stored values are identical.
void IsStalfosPartsInRangeFilter::setup(ksys::act::Actor* actor, f32 range, f32 home_range,
                                        f32 height_range) {
    actor->getHomePos(&mHomePos);
    mCenter = actor->getMtx().getTranslation();
    mRangeSq = sead::Mathf::square(range);
    mHomeRangeSq = sead::Mathf::square(home_range);
    mHeightRange = height_range;
}

}  // namespace uking::ai
