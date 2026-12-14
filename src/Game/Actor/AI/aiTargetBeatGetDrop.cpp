#include "Game/Actor/AI/aiTargetBeatGetDrop.h"

#include "Game/Actor/AI/aiIsDroppedEatSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetBeatGetDrop::TargetBeatGetDrop(const InitArg& arg) : TargetBeatCheck(arg) {}

TargetBeatGetDrop::~TargetBeatGetDrop() = default;

bool TargetBeatGetDrop::init_(sead::Heap* heap) {
    return TargetBeatCheck::init_(heap);
}

void TargetBeatGetDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetBeatCheck::enter_(params);
    mHasAwarePlayerInNearRange = false;
}

// The distance and speed limits are effectively disabled so that only the actor flags decide
// whether a dropped target may be picked up.
static constexpr f32 cDropCheckRange = 999.0f;

// NON_MATCHING: codegen only. In the distance computation the compiler loads the components of
// the source position in a different order and pairs two of the position stores into a single
// instruction; the logic, the lambda and the rest of the function are identical.
bool TargetBeatGetDrop::findNearestDroppedTarget() {
    // Returns whether the actor referenced by @a link can no longer be picked up.
    auto isInvalidTarget = [this](ksys::act::BaseProcLink& link) {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(&link, &access);
        return access.checkFlag2(0x1e) ||
               isCatchTargetUncatchable(&link, cDropCheckRange, cDropCheckRange, sead::Mathf::pi(),
                                        getActor());
    };

    // Keep the target that was found previously as long as it can still be picked up.
    if (mDroppedTargetLink.hasProcInCalcState() && !isInvalidTarget(mDroppedTargetLink))
        return false;

    mDroppedTargetLink.reset();

    auto* actor = getActor();
    if (!actor)
        return false;

    auto* awareness = actor->getAwareness();
    if (!awareness)
        return false;

    f32 nearest_dist = *mSearchDist_s;
    IsDroppedEatSearchTargetFilter filter(getActor());
    while (auto* source = awareness->getSourcePool().getNextSource(&filter)) {
        ksys::act::BaseProcLink& link = source->getTargetLink();
        if (!link.hasProcInCalcState())
            continue;
        if (isInvalidTarget(link))
            continue;

        const sead::Vector3f pos = source->getMtx().getTranslation();
        const f32 dist = (mTargetPos - pos).length();
        if (dist < nearest_dist &&
            uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(getActor(), &pos, nullptr, -1)) {
            mDroppedTargetLink = link;
            nearest_dist = dist;
        }
    }

    return mDroppedTargetLink.hasProc();
}

void TargetBeatGetDrop::changeToPickUpDropChild() {
    ksys::act::BaseProcLink& bait_link = mTargetBaitLink;
    bait_link = mDroppedTargetLink;
    mDroppedTargetLink.reset();

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(mTargetBaitLink, "TargetBait", -1);
    pack.addBool(false, "IsNotice", -1);
    changeChild("ドロップ取得", &pack);
}

void TargetBeatGetDrop::calc_() {
    if (isCurrentChild("未撃破")) {
        mTargetPos = *getEnemyTargetPos(getActor());
        TargetBeatCheck::calc_();
        return;
    }

    if (!mHasAwarePlayerInNearRange)
        mHasAwarePlayerInNearRange = findAwarePlayerInNearRange(getActor())->hasProcInCalcState();

    findNearestDroppedTarget();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (mDroppedTargetLink.hasProcInCalcState()) {
            changeToPickUpDropChild();
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable()) {
        // Nothing to do; the child may still finish or fail on a later update.
    }
}

bool TargetBeatGetDrop::isChangeable() const {
    // Do not switch away from the pick-up child while there is no aware player nearby.
    if (isCurrentChild("ドロップ取得") && !mHasAwarePlayerInNearRange)
        return false;
    return ksys::act::ai::Ai::isChangeable();
}

void TargetBeatGetDrop::leave_() {
    TargetBeatCheck::leave_();
}

void TargetBeatGetDrop::loadParams_() {
    TargetBeatCheck::loadParams_();
    getStaticParam(&mSearchDist_s, "SearchDist");
}

}  // namespace uking::ai
