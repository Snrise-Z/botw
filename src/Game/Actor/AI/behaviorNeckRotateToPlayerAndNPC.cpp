#include "Game/Actor/AI/behaviorNeckRotateToPlayerAndNPC.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

// NON_MATCHING: clang emits the two zero-initialisation stores for the parameter pointers in the
// opposite order; the stored values are identical.
NeckRotateToPlayerAndNPC::NeckRotateToPlayerAndNPC(const InitArg& arg) : Behavior(arg) {}

NeckRotateToPlayerAndNPC::~NeckRotateToPlayerAndNPC() = default;

bool NeckRotateToPlayerAndNPC::init_(sead::Heap* heap) {
    return true;
}

ksys::act::AwarenessSourcePool*
NeckRotateToPlayerAndNPC::getSourcePool(ksys::act::AwarenessInstance* awareness) const {
    if (*mIsUseAwnSight_s) {
        // AwarenessSightSensor derives from AwarenessSensor, which owns the source pool that the
        // interface-only sensor model does not expose.
        if (auto* sensor = awareness->mSightSensor)
            return &reinterpret_cast<ksys::act::AwarenessSensor*>(sensor)->getSourcePool();
    }
    return &awareness->getSourcePool();
}

// NON_MATCHING: register allocation, instruction scheduling and the choice between a conditional
// select and branches when picking the source pool differ; the computed values are identical.
void NeckRotateToPlayerAndNPC::findPlayerOrNpcInViewCone() {
    auto* awareness = mActor->getAwareness();
    if (!awareness) {
        mLink.reset();
        return;
    }

    const f32 limit_distance = *mLimitDistance_s;

    const s32 num_sources = getSourcePool(awareness)->getNumSources();
    if (num_sources < 1) {
        mLink.reset();
        return;
    }

    for (s32 i = 0; i < num_sources; ++i) {
        auto* source = getSourcePool(awareness)->getSource(i);
        if (!source)
            continue;

        if (limit_distance >= 0.0f && source->getDistance() > limit_distance) {
            mLink.reset();
            return;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
            continue;

        if (!ksys::act::isPlayerProfile(accessor) && !ksys::act::isNPCProfile(accessor))
            continue;

        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        sead::Vector3f dir = accessor.getActorMtx().getTranslation() - actor_pos;
        dir.normalize();

        if (dir.dot(mActor->getMtx().getBase(2)) >= sead::Mathf::cos(*mLimitAngle_s)) {
            mLink = source->getTargetLink();
            return;
        }
    }

    mLink.reset();
}

// NON_MATCHING: clang writes the timer's value and previous-value fields in the opposite order;
// the stored values are identical.
void NeckRotateToPlayerAndNPC::enter() {
    findPlayerOrNpcInViewCone();
    mTimer.reset(static_cast<f32>(*mUpdateInterval_s));
}

void NeckRotateToPlayerAndNPC::calc() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        findPlayerOrNpcInViewCone();
        mTimer.reset(static_cast<f32>(*mUpdateInterval_s));
    }

    if (mLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLink, &accessor);
        uking::ai::setBoneControlLookAtPos(mActor, ksys::act::acc::getPreviousPos2(accessor));
    } else {
        uking::ai::clearBoneControlLookAt(mActor);
    }
}

void NeckRotateToPlayerAndNPC::leave() {
    uking::ai::clearBoneControlLookAt(mActor);
}

void NeckRotateToPlayerAndNPC::loadParams() {
    getS32(&mUpdateInterval_s, "UpdateInterval");
    getF32(&mLimitDistance_s, "LimitDistance");
    getF32(&mLimitAngle_s, "LimitAngle");
    getBool(&mIsUseAwnSight_s, "IsUseAwnSight");
}

}  // namespace uking::behavior
