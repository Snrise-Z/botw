#include "Game/Actor/Action/actionGuardianMoveToPosition.h"

#include "Game/Actor/actGuardian.h"
#include "Game/Actor/actGuardianMoveBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardian.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

GuardianMoveToPosition::GuardianMoveToPosition(const InitArg& arg) : GuardianActionBase(arg) {}

GuardianMoveToPosition::~GuardianMoveToPosition() = default;

bool GuardianMoveToPosition::init_(sead::Heap* heap) {
    return GuardianActionBase::init_(heap);
}

void GuardianMoveToPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianActionBase::enter_(params);

    mFlags.set(Flag::Changeable);
    mTimer = 1.0f;

    auto* nav = getActor()->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return;
    }

    nav->setGoalPosFlag();
    nav->resetSearchResult();
}

void GuardianMoveToPosition::leave_() {
    GuardianActionBase::leave_();

    if (auto* nav = getActor()->getNavMeshCharacter())
        nav->resetSearchResult();
}

void GuardianMoveToPosition::loadParams_() {
    GuardianActionBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDecelerate_s, "Decelerate");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

// NON_MATCHING: codegen only. The original fills in the candidate list's free list before zeroing
// the candidate array, compares `num > 0` against zero, and converts the candidate position with
// wide copies; here the zeroing comes first, the comparison is against one and the position is
// copied with narrower moves. The values and the resulting candidate list are identical.
void GuardianMoveToPosition::calc_() {
    GuardianActionBase::calc_();

    auto* nav = getActor()->getNavMeshCharacter();
    auto* move = getGuardianMoveController();
    if (!nav || !move) {
        setFailed();
        return;
    }

    if (nav->getState() == 2) {
        setFinished();
        return;
    }

    const sead::Vector3f targetPos = *mDynTargetPos_d;
    const sead::Vector3f actorPos = getActor()->getMtx().getTranslation();
    const sead::Vector3f delta = targetPos - actorPos;
    const f32 dist = delta.length();
    if (dist < 4.0f) {
        setFinished();
        return;
    }

    if (mTimer > 0.0f) {
        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer <= 0.0f) {
            // Query the nav mesh for up to four positions spread out along the way to the target
            // and steer the Guardian towards the ones that are on the nav mesh.
            uking::act::GuardianMoveBase::TargetPosCandidateList list;
            const s32 num = sead::Mathf::ceil(dist * 0.125f);
            const s32 numQueries = sead::Mathi::min(num, 4);
            if (num > 0) {
                const f32 denominator = static_cast<f32>(numQueries) + 2.0f;
                for (s32 i = 0; i < numQueries; ++i) {
                    const f32 rate = (static_cast<f32>(i) + 3.0f) / denominator;
                    const sead::Vector3f queryPos = actorPos + delta * rate;

                    sead::Vector3f pos;
                    if (nav->queryNearestPosition(&pos, queryPos, 10.0f).isValid()) {
                        if (list.mCandidates.size() < list.mCandidates.capacity()) {
                            auto* node = list.mFreeList;
                            if (node)
                                list.mFreeList = node->mNext;
                            node->mPos.set(pos);
                            list.mCandidates.pushBack(node);
                        }
                    }
                }
            }

            mTimer = 30.0f;

            if (!list.mCandidates.isEmpty()) {
                auto* begin = reinterpret_cast<sead::Vector3f**>(list.mCandidates.data());
                nav->setTargetPositions(begin, begin + list.mCandidates.size());
            }
        }
    }
}

void GuardianMoveToPosition::calcMoveDir(uking::act::Guardian::MoveCtl* move,
                                         uking::act::Guardian* guardian) {
    auto* actor = getGuardian();
    if (!actor || actor != guardian) {
        GuardianMoveDirCalc::calcMoveDir(move, guardian);
        return;
    }

    if (getGParamListObjectGuardian(guardian)->mGuardianControllerType.ref() == 2)
        calcMoveDirToTargetPos(move);
    else
        calcMoveDirFromNavPath(move, guardian);
}

// NON_MATCHING: codegen only. The original clamps the vertical component of the direction before
// the branch that normalises the horizontal direction, so it keeps the clamped value in a callee
// saved floating point register; here the clamp is evaluated after the merge point and the
// components are multiplied in a different order. The computed direction and distance are the
// same.
void GuardianMoveToPosition::calcMoveDirToTargetPos(uking::act::Guardian::MoveCtl* move) {
    const sead::Vector3f targetPos = *mDynTargetPos_d;
    const sead::Vector3f actorPos = getActor()->getMtx().getTranslation();
    sead::Vector3f dir = targetPos - actorPos;
    const f32 dist = dir.normalize();

    move->mDir = dir;
    move->mDir2 = dir;
    move->mDir.y = 0.0f;
    move->mDist = sead::Mathf::clampMax(dist, 12.0f);
    move->mDir.normalize();

    move->mDir.y = sead::Mathf::max(dir.y, -0.1f);
    move->mDir.normalize();

    move->mRightDir = move->mSavedRightDir;
    move->mUpDir = sead::Vector3f::ey;
}

// NON_MATCHING: codegen only. The nav mesh state bytes the original reads under the lock are
// copied to the stack before they are compared; here they stay in a register.
void GuardianMoveToPosition::calcMoveDirFromNavPath(uking::act::Guardian::MoveCtl* move,
                                                    uking::act::Guardian* guardian) {
    auto* nav = guardian->getNavMeshCharacter();
    if (!nav) {
        GuardianMoveDirCalc::calcMoveDir(move, guardian);
        return;
    }

    bool use_nav = false;
    const u8 state = nav->getState();
    if (state != 3) {
        const u8 state2 = nav->getState();
        if (state2 != 0)
            use_nav = true;
    }

    const sead::Vector3f targetPos = *mDynTargetPos_d;
    const sead::Vector3f actorPos = getActor()->getMtx().getTranslation();

    if (use_nav) {
        nav->mCS.lock();
        move->mDir.set(nav->getMoveDir());
        nav->mCS.unlock();

        nav->mCS.lock();
        move->mDir2.set(nav->getSearchDirection());
        nav->mCS.unlock();

        const f32 len = move->mDir2.normalize();
        move->mDist = sead::Mathf::min(len, *mSpeed_s);
    }

    if (!use_nav || move->mDir2.isNan()) {
        sead::Vector3f dir = targetPos - actorPos;
        dir.normalize();
        move->mDist = 0.0f;
        move->mDir = dir;
        move->mDir2 = dir;
    }

    move->mRightDir = move->mSavedRightDir;
    move->mUpDir = sead::Vector3f::ey;
}

}  // namespace uking::action
