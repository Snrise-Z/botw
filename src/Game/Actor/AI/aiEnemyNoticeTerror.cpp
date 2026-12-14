#include "Game/Actor/AI/aiEnemyNoticeTerror.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSenseSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

namespace {

/// Returns a random value in [min, max), or min if the range is empty.
s32 randomNoticeTime(s32 min, s32 max) {
    if (min != max)
        min += sead::GlobalRandom::instance()->getU32(max - min);
    return min;
}

}  // namespace

EnemyNoticeTerror::EnemyNoticeTerror(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoticeTerror::~EnemyNoticeTerror() = default;

bool EnemyNoticeTerror::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNoticeTerror::enter_(ksys::act::ai::InlineParamPack* params) {
    findTerrorSource(&mTerrorSource);
    mLastTerrorSource = mTerrorSource;

    const s32 wait_time = *mWaitTime_s;
    const s32 wait_time_max = static_cast<s32>(wait_time * 1.1f);
    mWaitTimerMin = sead::Mathi::min(wait_time, wait_time_max);
    mWaitTimerMax = sead::Mathi::max(wait_time, wait_time_max);
    mWaitTimer = static_cast<f32>(randomNoticeTime(mWaitTimerMin, mWaitTimerMax));

    noticeTerrorSource();
}

// NON_MATCHING: register allocation and instruction scheduling around the horizontal distance
// calculation differ; the values that are computed and compared are identical.
void EnemyNoticeTerror::calc_() {
    if ((mTerrorSource.flags & 1) && mTerrorSource.link != mLastTerrorSource.link &&
        mTerrorSource.flags != mLastTerrorSource.flags) {
        mLastTerrorSource = mTerrorSource;
    }

    findTerrorSource(&mTerrorSource);

    if (!(mTerrorSource.flags & 1) && isTerrorSourceGone())
        ksys::Timer::update(&mWaitTimer, -1.0f);
    else
        mWaitTimer = static_cast<f32>(randomNoticeTime(mWaitTimerMin, mWaitTimerMax));

    auto* child = getCurrentChild();
    sead::Vector3f pos;
    if (getSourceActorOrLastPos(&pos))
        child->setDynamicParam(pos, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (mWaitTimer <= 0.0f) {
            if (auto* links = getEnemyOrNpcNoticedActorLinks(getActor()))
                removeNoticedActorLinkFlags(links, &mTerrorSource.link, 2);
            setFinished();
            return;
        }

        if (isCurrentChild("気づき")) {
            changeToEscapeChild();
            return;
        }

        if (isCurrentChild("逃走")) {
            changeToGazeChild();
            return;
        }

        setFinished();
        return;
    }

    if (!child->isChangeable())
        return;

    if (mWaitTimer <= 0.0f) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(getActor()))
            removeNoticedActorLinkFlags(links, &mTerrorSource.link, 2);
        setFinished();
        return;
    }

    if (isCurrentChild("眺める")) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = pos.x - actor_pos.x;
        const f32 dz = pos.z - actor_pos.z;
        const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);
        const f32 dy = pos.y - actor_pos.y;
        if (dist < *mNoWarnDist_s && *mNoWarnHeightMin_s < dy && dy < *mNoWarnHeightMax_s)
            changeToEscapeChild();
    }
}

bool EnemyNoticeTerror::findTerrorSource(TerrorSource* source) {
    source->link.reset();
    source->flags = 0;

    auto* awareness = getActor()->getAwareness();
    if (!awareness)
        return false;

    auto* sensor = awareness->mSenseSensor;
    if (!sensor)
        return false;

    auto& pool = sensor->getSourcePool();
    if (pool.getNumSources() < 1)
        return false;

    auto* source_actor = pool.getSource(0);
    if (!source_actor)
        return false;

    source->link = source_actor->getTargetLink();
    source->pos = source_actor->getLastPos();
    source->flags |= 1;
    if (source_actor->isFlagSet(3) || source_actor->isFlagSet(4))
        source->flags |= 2;

    return true;
}

// NON_MATCHING: clang combines the loop's returns into a single boolean instead of branching to
// separate return blocks; the value that is returned is identical.
bool EnemyNoticeTerror::isTerrorSourceGone() {
    auto* awareness = getActor()->getAwareness();
    if (!awareness)
        return true;

    auto& pool = awareness->getSourcePool();
    if (pool.getNumSources() < 1)
        return true;

    for (s32 i = 0; i < pool.getNumSources(); ++i) {
        auto* source = pool.getSource(i);
        if (source) {
            if (source->getDistance() > *mNoTerrorDist_s)
                return true;

            if (source->getTargetLink() == mLastTerrorSource.link)
                return false;

            if ((mLastTerrorSource.flags & 2) && (source->isFlagSet(3) || source->isFlagSet(4)))
                return false;
        }
    }

    return true;
}

// NON_MATCHING: clang writes the copied position with a paired store instead of three separate
// stores; the stored values are identical.
bool EnemyNoticeTerror::getSourceActorOrLastPos(sead::Vector3f* pos) {
    ksys::act::BaseProcLink* link;
    if (mTerrorSource.flags & 1) {
        if (!mTerrorSource.link.hasProcInCalcState()) {
            *pos = mTerrorSource.pos;
            return true;
        }
        link = &mTerrorSource.link;
    } else {
        if (!(mLastTerrorSource.flags & 1))
            return false;

        if (!mLastTerrorSource.link.hasProcInCalcState()) {
            *pos = mLastTerrorSource.pos;
            return true;
        }
        link = &mLastTerrorSource.link;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    *pos = accessor.getActorMtx().getTranslation();
    return true;
}

void EnemyNoticeTerror::changeToGazeChild() {
    sead::Vector3f pos;
    getSourceActorOrLastPos(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("眺める", &pack);
}

void EnemyNoticeTerror::changeToNoticeChild() {
    sead::Vector3f pos;
    getSourceActorOrLastPos(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("気づき", &pack);
}

void EnemyNoticeTerror::changeToEscapeChild() {
    sead::Vector3f pos;
    getSourceActorOrLastPos(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("逃走", &pack);
}

void EnemyNoticeTerror::noticeTerrorSource() {
    auto* links = getEnemyOrNpcNoticedActorLinks(getActor());
    auto* target_link = getEnemyTargetLink(getActor());
    if (target_link && *target_link == mTerrorSource.link) {
        changeToEscapeChild();
        return;
    }

    if (links) {
        if (hasProcLinkWithFlags(links, &mTerrorSource.link, 2, false)) {
            changeToEscapeChild();
            return;
        }
        addNoticedActorLink(links, &mTerrorSource.link, 2);
    }

    changeToNoticeChild();
}

void EnemyNoticeTerror::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyNoticeTerror::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoWarnDist_s, "NoWarnDist");
    getStaticParam(&mNoWarnHeightMin_s, "NoWarnHeightMin");
    getStaticParam(&mNoWarnHeightMax_s, "NoWarnHeightMax");
    getStaticParam(&mNoTerrorDist_s, "NoTerrorDist");
}

}  // namespace uking::ai
