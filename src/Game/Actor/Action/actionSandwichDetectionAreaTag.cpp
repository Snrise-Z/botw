#include "Game/Actor/Action/actionSandwichDetectionAreaTag.h"

#include <cstring>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

SandwichDetectionAreaTag::SandwichDetectionAreaTag(const InitArg& arg) : AreaActionBase(arg) {
    std::memset(mObservedActorFlags, 0xff, sizeof(mObservedActorFlags));
    mTargetInArea = false;
    mTargetInAreaPrev = false;
}

SandwichDetectionAreaTag::~SandwichDetectionAreaTag() = default;

bool SandwichDetectionAreaTag::init_(sead::Heap* heap) {
    const ksys::phys::ContactLayer layers[] = {
        ksys::phys::ContactLayer::SensorObject,    ksys::phys::ContactLayer::SensorSmallObject,
        ksys::phys::ContactLayer::SensorEnemy,     ksys::phys::ContactLayer::SensorChemical,
        ksys::phys::ContactLayer::SensorQueryOnly,
    };

    mContactLayers.tryAllocBuffer(5, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    for (s32 i = 0; i < 5; ++i)
        mContactLayers[i].layer = layers[i];
    return true;
}

void SandwichDetectionAreaTag::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void SandwichDetectionAreaTag::leave_() {
    AreaActionBase::leave_();
}

void SandwichDetectionAreaTag::loadParams_() {}

bool SandwichDetectionAreaTag::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (mTargetInArea)
        return true;

    mTargetInArea = accessor->hasProc();
    mTargetInArea &= !accessor->hasTag(ksys::act::tags::ExclusionFromSandwichDetection);
    mTargetInArea &= accessor->getName() != "GameROMPlayer";
    return mTargetInArea;
}

void SandwichDetectionAreaTag::preObserve() {
    std::memset(mObservedActorFlags, 0xff, sizeof(mObservedActorFlags));
    mTargetInArea = false;
}

// NON_MATCHING: the non-virtual thunk clone folds the actor-observer subobject adjustment into
// the mTargetInAreaPrev member offset instead of materialising the outer object pointer first, so
// one pointer adjustment instruction is absent; the logic is identical.
void SandwichDetectionAreaTag::postObserve() {
    if (mActor) {
        if (mTargetInArea) {
            if (!mTargetInAreaPrev)
                mActor->emitBasicSigOn();
        } else if (mTargetInAreaPrev) {
            mActor->emitBasicSigOff();
        }
    }
    mTargetInAreaPrev = mTargetInArea;
}

bool SandwichDetectionAreaTag::shouldSkipCollisionBodyForPreviousAreas(
    const uking::act::CollisionBodyIterator& body, s32 prev_area_col) {
    return !ActorObserverBase::shouldSkipCollisionBodyForPreviousAreas(body, prev_area_col);
}

bool SandwichDetectionAreaTag::shouldSkipContactPointForPreviousAreas(
    const ksys::phys::ContactPointInfo::Iterator& point, s32 prev_area_col) {
    return !ActorObserverBase::shouldSkipContactPointForPreviousAreas(point, prev_area_col);
}

const sead::Buffer<uking::act::ObserverContactLayer>*
SandwichDetectionAreaTag::getContactLayers() const {
    return &mContactLayers;
}

void SandwichDetectionAreaTag::calc_() {
    AreaActionBase::calc_();
}

}  // namespace uking::action
