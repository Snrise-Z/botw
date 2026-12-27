#include "Game/Actor/AI/aiGiantEscapeFromDamageWater.h"
#include <algorithm>
#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

static constexpr f32 cSearchRadius = 10.0f;
static constexpr f32 cRetryFrames = 60.0f;

GiantEscapeFromDamageWater::GiantEscapeFromDamageWater(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GiantEscapeFromDamageWater::~GiantEscapeFromDamageWater() = default;

bool GiantEscapeFromDamageWater::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

void GiantEscapeFromDamageWater::enter_(ksys::act::ai::InlineParamPack* params) {
    searchEscapePoints();
    mRetryTimer.reset(cRetryFrames);
    changeChild("初回探索", nullptr);
}

// NON_MATCHING: Candidate copies are rescheduled and the bounded count is clamped as an s32.
void GiantEscapeFromDamageWater::searchEscapePoints() {
    auto* control = getEnemyNavSearchControl(mActor);
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!control || !nav_mesh)
        return;

    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f forward;
    action::getActorFrontOnGravityPlane(&forward, mActor);

    sead::SafeArray<sead::Vector3f, 8> candidates;
    s32 count = 0;
    const auto add_candidate = [&](const sead::Vector3f& center) {
        sead::Vector3f point;
        if (nav_mesh->queryNearestPosition(&point, center, cSearchRadius).isValid())
            candidates[count++] = point;
    };
    if (hasEnemyTarget(mActor))
        add_candidate(*getEnemyTargetPos(mActor));
    add_candidate(pos);

    // The angular step is truncated to whole radians before alternating left and right.
    const s32 step = s32(sead::Mathf::pi2() / (candidates.size() - count));
    for (s32 i = count; i < candidates.size(); ++i) {
        const s32 turn = i / 2 + 1;
        auto dir = forward;
        sead::rotateY(&dir, (i % 2 ? -turn : turn) * step);
        add_candidate(dir * cSearchRadius * 1.5f + pos);
    }

    if (auto* impl = control->getImpl()) {
        impl->setTargetPositions(candidates.begin(),
                                 {candidates.getBufferPtr(), std::min(count, candidates.size())});
        control->setState(0);
    }
}

inline bool GiantEscapeFromDamageWater::getEscapePoint(sead::Vector3f* point) const {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    nav_mesh->mCS.lock();
    const auto goal = nav_mesh->getSearchGoalPos();
    nav_mesh->mCS.unlock();
    if (goal.isNan())
        return false;
    *point = goal;
    return true;
}

inline void GiantEscapeFromDamageWater::changeToMove(const sead::Vector3f& point) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(point, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: The first goal's Z NaN test compares the magnitude bits against infinity with
// a strict inequality rather than against the next bit pattern with an inclusive one.
void GiantEscapeFromDamageWater::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            if (child->isFailed())
                setFailed();
            else
                setFinished();
        } else if (isCurrentChild("初回探索")) {
            auto* control = getEnemyNavSearchControl(mActor);
            sead::Vector3f point;
            if (control && control->getState() == 1 && getEscapePoint(&point)) {
                changeToMove(point);
                return;
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("待機", &pack);
        } else {
            setFailed();
        }
        return;
    }

    if (!child->isChangeable() || isCurrentChild("移動"))
        return;
    if (!isCurrentChild("初回探索") && !isCurrentChild("待機"))
        return;

    auto* control = getEnemyNavSearchControl(mActor);
    if (!control || control->getState() == 0)
        return;
    if (control->getState() == 1) {
        sead::Vector3f point;
        if (getEscapePoint(&point))
            changeToMove(point);
    } else {
        mRetryTimer.update();
        if (mRetryTimer.value <= sead::Mathf::epsilon()) {
            setNavGoalToTargetPos();
            mRetryTimer.reset(cRetryFrames);
        }
    }
}

void GiantEscapeFromDamageWater::setNavGoalToTargetPos() {
    auto* control = getEnemyNavSearchControl(mActor);
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!control || !nav_mesh || !hasEnemyTarget(mActor))
        return;

    sead::Vector3f point;
    if (!nav_mesh->queryNearestPosition(&point, *getEnemyTargetPos(mActor), cSearchRadius)
             .isValid())
        return;
    if (auto* impl = control->getImpl()) {
        impl->setGoalPos(point);
        control->setState(0);
    }
}

bool GiantEscapeFromDamageWater::isChangeable() const {
    if (isCurrentChild("移動")) {
        if (auto* nav_mesh = mActor->getNavMeshCharacter())
            return Ai::isChangeable() && (nav_mesh->getNavMeshInfo() & 0xffff) != 0x17;
    }
    return Ai::isChangeable();
}

void GiantEscapeFromDamageWater::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantEscapeFromDamageWater::loadParams_() {}

}  // namespace uking::ai
