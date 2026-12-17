#include "Game/Actor/AI/aiAnimalRangeKeepMoveWithLOS.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

namespace {

/// Returns whether @a type is one of the restricted target types (2, 3, 5, 6, 7) for which the
/// actor keeps moving instead of searching for a path. Type 4 is treated like an unrestricted
/// target. The offset is masked to 6 bits as in the original.
bool isKeepMoveRestrictedType(u32 type) {
    return (type - 2) < 6 && ((type - 2) & 0x3f) != 2;
}

}  // namespace

AnimalRangeKeepMoveWithLOS::AnimalRangeKeepMoveWithLOS(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

AnimalRangeKeepMoveWithLOS::~AnimalRangeKeepMoveWithLOS() = default;

bool AnimalRangeKeepMoveWithLOS::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

// NON_MATCHING: codegen only. The original copies the target position as a wider store pair and
// spills the restricted target type to the stack, while this version keeps it in a register; the
// range check is also emitted with the unsigned-branch encoding.
void AnimalRangeKeepMoveWithLOS::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 no_path_timer = *mNoPathTimer_s;
    mNoPathTimerMin = no_path_timer;
    mNoPathTimerMax = no_path_timer;
    mNoPathTimer = static_cast<f32>(no_path_timer);

    const s32 find_path_begin_timer = *mFindPathBeginTimer_s;
    mFindPathBeginTimerMin = find_path_begin_timer;
    mFindPathBeginTimerMax = find_path_begin_timer;
    mFindPathBeginTimer = static_cast<f32>(find_path_begin_timer);

    mIsTargetRestricted = mWolfLink->isCurrentTargetRestricted();
    mTargetPos = mWolfLink->getTargetInfo().mPosition;

    const sead::Vector3f actor_pos = mWolfLink->getMtx().getTranslation();
    const f32 dx = mWolfLink->getTargetInfo().mPosition.x - actor_pos.x;
    const f32 dz = mWolfLink->getTargetInfo().mPosition.z - actor_pos.z;
    mTargetDistanceSq = dx * dx + dz * dz;

    mTargetReachable = mWolfLink->mFlags.isOnBit(13);

    if (mTargetReachable) {
        changeToApproach();
        return;
    }

    if (!mIsTargetRestricted) {
        changeToPathSearchChild();
        return;
    }

    if (isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType()))
        changeToApproach();
    else
        changeToPathSearchChild();
}

// NON_MATCHING: codegen only. The register allocator assigns different registers to the pack and
// to the no-path timer's random range, and schedules the timer reset differently; the computed
// values and the control flow are identical.
void AnimalRangeKeepMoveWithLOS::changeToPathSearchChild() {
    if (isFailed())
        return;
    if (isCurrentChild("パス検索"))
        return;

    mFlags.reset(Flag::Changeable);
    mNoPathTimer = static_cast<f32>(
        sead::GlobalRandom::instance()->getS32Range(mNoPathTimerMin, mNoPathTimerMax));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("パス検索", &pack);
}

// NON_MATCHING: codegen only. The register allocator assigns different registers to the pack and
// to the no-path timer's random range, and schedules the timer reset differently; the computed
// values and the control flow are identical.
void AnimalRangeKeepMoveWithLOS::changeToApproach() {
    if (isFailed())
        return;
    if (isCurrentChild("接近"))
        return;

    mFlags.reset(Flag::Changeable);
    mNoPathTimer = static_cast<f32>(
        sead::GlobalRandom::instance()->getS32Range(mNoPathTimerMin, mNoPathTimerMax));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("接近", &pack);
}

// NON_MATCHING: codegen only. The register allocator picks different registers for the two
// timers' random ranges and the float comparisons use the equivalent alternative branch encoding.
void AnimalRangeKeepMoveWithLOS::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    mTargetPos = *getEnemyTargetPos(mActor);
    child->setDynamicParam(mTargetPos, "TargetPos");

    mIsTargetRestricted = mWolfLink->isCurrentTargetRestricted();

    const sead::Vector3f actor_pos = mWolfLink->getMtx().getTranslation();
    const f32 dx = mWolfLink->getTargetInfo().mPosition.x - actor_pos.x;
    const f32 dz = mWolfLink->getTargetInfo().mPosition.z - actor_pos.z;
    mTargetDistanceSq = dx * dx + dz * dz;

    mTargetReachable = mWolfLink->mFlags.isOnBit(13);

    if (mIsTargetRestricted || mFindPathBeginTimer > 0.0f)
        mNoPathTimer = static_cast<f32>(
            sead::GlobalRandom::instance()->getS32Range(mNoPathTimerMin, mNoPathTimerMax));
    else
        ksys::Timer::update(&mNoPathTimer, -1.0f);

    if (mIsTargetRestricted || mTargetReachable)
        mFindPathBeginTimer = static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(
            mFindPathBeginTimerMin, mFindPathBeginTimerMax));
    else
        ksys::Timer::update(&mFindPathBeginTimer, -1.0f);

    if (!handleNavMoveFailed())
        return;

    if (child->isFinished() || child->isFailed())
        handlePathSearchResult();
    else
        updateChildByPathSearchResult();
}

bool AnimalRangeKeepMoveWithLOS::handleNavMoveFailed() {
    auto* nav = mWolfLink->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return false;
    }

    // 3: the path search failed.
    if (nav->getState() != 3)
        return true;

    nav->resetSearchResult();

    // 3: the path to the target was unreachable.
    if (nav->getFailureType() != 3)
        return false;

    mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 3);
    mIsTargetRestricted = true;
    mWolfLink->clearTarget();
    setFailed();
    return false;
}

// NON_MATCHING: codegen only. The register allocator picks different registers for the timers'
// random ranges and the branch that selects the restriction type is emitted in a different order.
void AnimalRangeKeepMoveWithLOS::handlePathSearchResult() {
    // The original reads the current child here even though it checks it by name below.
    getCurrentChild();

    if (!isCurrentChild("パス検索") && !isCurrentChild("接近")) {
        changeToLeaveOrNormalAction();
        return;
    }

    auto* nav = mWolfLink->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return;
    }

    // 1: the path search returned a result.
    if (nav->getState() == 1) {
        if (!mTargetReachable) {
            mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 4);
            mIsTargetRestricted = true;
        } else {
            mFindPathBeginTimer = static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(
                mFindPathBeginTimerMin, mFindPathBeginTimerMax));
            mNoPathTimer = static_cast<f32>(
                sead::GlobalRandom::instance()->getS32Range(mNoPathTimerMin, mNoPathTimerMax));
        }
    } else {
        // The restriction to apply depends on the reported failure type.
        if (nav->getFailureType() == 2)
            mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 7);
        else
            mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 3);
        mIsTargetRestricted = true;
        setFailed();
    }

    changeToLeaveOrNormalAction();
}

// NON_MATCHING: codegen only. The compiler lays the initial path-search block out inline instead
// of after the main body and allocates the registers differently; the checks and given values are
// identical.
void AnimalRangeKeepMoveWithLOS::updateChildByPathSearchResult() {
    if (mFindPathBeginTimer <= 0.0f) {
        if (!mIsTargetRestricted) {
            changeToPathSearchChild();
            return;
        }

        if (!isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType())) {
            changeToPathSearchChild();
            return;
        }
    }

    if (!mIsTargetRestricted && mNoPathTimer <= 0.0f) {
        mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 2);
        mIsTargetRestricted = true;
        return;
    }

    if (isCurrentChild("通常行動")) {
        bool forced_leave = false;
        if (mIsTargetRestricted)
            forced_leave = isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType());

        if (!forced_leave && mTargetDistanceSq > *mCloseStartDist_s * *mCloseStartDist_s) {
            changeToApproach();
            return;
        }

        if (mTargetDistanceSq < *mLeaveStartDist_s * *mLeaveStartDist_s) {
            mFlags.set(Flag::Changeable);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mTargetPos, "TargetPos", -1);
            changeChild("離脱", &pack);
        }
        return;
    }

    if (isCurrentChild("離脱")) {
        if (!uking::act::isNavMeshFrontClear(nullptr, -1.0f, mWolfLink)) {
            mFlags.reset(Flag::Changeable);
            changeChild("崖である", nullptr);
            return;
        }

        if (mTargetDistanceSq > *mLeaveEndDist_s * *mLeaveEndDist_s) {
            mFlags.set(Flag::Changeable);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mTargetPos, "TargetPos", -1);
            changeChild("通常行動", &pack);
        }
        return;
    }

    if (isCurrentChild("接近")) {
        if (!uking::act::isNavMeshFrontClear(nullptr, -1.0f, mWolfLink)) {
            mFlags.reset(Flag::Changeable);
            changeChild("崖である", nullptr);
            return;
        }

        bool forced_normal = false;
        if (mIsTargetRestricted)
            forced_normal = isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType());

        if (forced_normal || mTargetDistanceSq < *mCloseEndDist_s * *mCloseEndDist_s) {
            mFlags.set(Flag::Changeable);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mTargetPos, "TargetPos", -1);
            changeChild("通常行動", &pack);
        }
        return;
    }

    if (isCurrentChild("パス検索")) {
        if (!uking::act::isNavMeshFrontClear(nullptr, -1.0f, mWolfLink)) {
            mFlags.reset(Flag::Changeable);
            changeChild("崖である", nullptr);
            return;
        }

        if (!mTargetReachable)
            return;
        if (!mIsTargetRestricted)
            return;

        if (isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType()))
            changeToLeaveOrNormalAction();
    }
}

// NON_MATCHING: codegen only. The restricted target type is spilled to the stack by the original,
// the range check uses the unsigned-branch encoding and register allocation differs.
void AnimalRangeKeepMoveWithLOS::changeToLeaveOrNormalAction() {
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        mTargetDistanceSq <= *mLeaveEndDist_s * *mLeaveEndDist_s) {
        mFlags.set(Flag::Changeable);
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mTargetPos, "TargetPos", -1);
        changeChild("離脱", &pack);
        return;
    }

    bool forced_normal = false;
    if (mIsTargetRestricted)
        forced_normal = isKeepMoveRestrictedType(mWolfLink->getCurrentTargetRestrictedType());

    if (!forced_normal && mTargetDistanceSq > *mCloseStartDist_s * *mCloseStartDist_s) {
        changeToApproach();
        return;
    }

    mFlags.set(Flag::Changeable);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("通常行動", &pack);
}

void AnimalRangeKeepMoveWithLOS::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalRangeKeepMoveWithLOS::loadParams_() {
    getStaticParam(&mFindPathBeginTimer_s, "FindPathBeginTimer");
    getStaticParam(&mNoPathTimer_s, "NoPathTimer");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
    getStaticParam(&mDistFailOnUnreachablePath_s, "DistFailOnUnreachablePath");
}

bool AnimalRangeKeepMoveWithLOS::isChangeable() const {
    return ksys::act::ai::Ai::isChangeable();
}

}  // namespace uking::ai
