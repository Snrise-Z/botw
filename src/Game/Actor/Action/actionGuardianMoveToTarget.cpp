#include "Game/Actor/Action/actionGuardianMoveToTarget.h"

#include "Game/Actor/actGuardian.h"
#include "Game/Actor/actGuardianMoveBase.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardian.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

GuardianMoveToTarget::GuardianMoveToTarget(const InitArg& arg) : GuardianActionBase(arg) {}

GuardianMoveToTarget::~GuardianMoveToTarget() = default;

bool GuardianMoveToTarget::init_(sead::Heap* heap) {
    return GuardianActionBase::init_(heap);
}

void GuardianMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianActionBase::enter_(params);

    mFlags.set(Flag::Changeable);
    mTimer = 1.0f;

    auto* nav = getActor()->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return;
    }

    nav->requestMove();
    nav->resetSearchResult();
}

void GuardianMoveToTarget::leave_() {
    GuardianActionBase::leave_();

    auto* nav = getActor()->getNavMeshCharacter();
    if (!nav)
        return;

    nav->resetSearchResult();
}

void GuardianMoveToTarget::loadParams_() {
    GuardianActionBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
}

// NON_MATCHING: only codegen differs. The original spills the state byte to the stack while we keep
// it in a register; this shifts the candidate list to a different stack slot and swaps the order of
// the two state comparisons. The computed values are the same.
void GuardianMoveToTarget::calc_() {
    GuardianActionBase::calc_();

    auto* nav = getActor()->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return;
    }

    auto* move = getGuardianMoveController();
    if (!move) {
        setFailed();
        return;
    }

    const u8 state = nav->getState();
    if (state == 3) {
        setFailed();
        return;
    }
    if (state == 2) {
        setFinished();
        return;
    }

    if (mTimer > 0.0f) {
        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer <= 0.0f) {
            uking::act::GuardianMoveBase::TargetPosCandidateList list;
            const s32 num = move->collectPositions(&list);
            mTimer = static_cast<f32>(num);

            if (list.mCandidates.size() <= 0)
                return;

            auto* begin = reinterpret_cast<sead::Vector3f**>(list.mCandidates.data());
            nav->setTargetPositions(begin, begin + list.mCandidates.size());
        }
    }
}

// NON_MATCHING: only codegen differs. The original spills the two state bytes to the stack and
// copies the position/search direction vectors in wider chunks than we do; this changes register
// allocation and the candidate list's stack offset. The computed values are the same.
void GuardianMoveToTarget::calcMoveDir(uking::act::Guardian::MoveCtl* move,
                                       uking::act::Guardian* guardian) {
    auto* nav = getActor()->getNavMeshCharacter();
    if (!nav) {
        GuardianMoveDirCalc::calcMoveDir(move, guardian);
        return;
    }

    bool use_nav = false;
    const u8 state = nav->getState();
    if (state != 3) {
        const u8 state2 = nav->getState();
        if (state2 != 0)
            use_nav = getGParamListObjectGuardian(guardian)->mGuardianControllerType.ref() == 1;
    }

    auto* move_ctl = getGuardianMoveController();
    if (!move_ctl)
        return;

    uking::act::GuardianMoveBase::TargetPosCandidateList list;
    move_ctl->collectPositions(&list);

    if (use_nav) {
        nav->mCS.lock();
        move->mDir = nav->getPosition();
        nav->mCS.unlock();

        nav->mCS.lock();
        move->mDir2 = nav->getSearchDirection();
        nav->mCS.unlock();

        f32 len = move->mDir2.length();
        if (len > 0.0f)
            move->mDir2 *= 1.0f / len;
        move->mDist = *mSpeed_s < len ? *mSpeed_s : len;
    }

    if (!use_nav || move->mDir2.isNan()) {
        if (list.mCandidates.size() < 1) {
            move->mDir = move->mCurrentPos;
            move->mDir2 = move->mCurrentPos;
            move->mDist = 0.0f;
        } else {
            sead::Vector3f dir = list.mCandidates[0]->mPos - getActor()->getMtx().getTranslation();
            const f32 len = dir.length();
            if (len > 0.0f)
                dir *= 1.0f / len;
            move->mDir = dir;
            move->mDir2 = dir;
            move->mDist = 0.0f;
        }
    }

    move->mRightDir = move->mSavedRightDir;
    move->mUpDir = sead::Vector3f::ey;
}

}  // namespace uking::action
