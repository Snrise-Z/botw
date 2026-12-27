#include "Game/Actor/Action/actionAnmDirectionMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AnmDirectionMove::AnmDirectionMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnmDirectionMove::~AnmDirectionMove() = default;

bool AnmDirectionMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the local X and Z components are selected without branching on Direction.
void AnmDirectionMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
    mDirectionSign = 1.0f;
    if (*mDirection_s == 1)
        mLocalMoveDir.set(1.0f, 0.0f, 0.0f);
    else
        mLocalMoveDir.set(0.0f, 0.0f, 1.0f);
}

void AnmDirectionMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void AnmDirectionMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUsereachableCheck_s, "UsereachableCheck");
    getStaticParam(&mASName_s, "ASName");
}

void AnmDirectionMove::calc_() {
    ksys::act::ai::Action::calc_();
}

f32 AnmDirectionMove::getReachableMoveDistance(f32 distance) {
    if (!*mUsereachableCheck_s)
        return distance;

    auto dir = mLocalMoveDir * mDirectionSign;
    dir.rotate(mActor->getMtx());
    const auto pos = mActor->getMtx().getTranslation();
    auto end = pos + dir * distance;
    act::checkNavMeshLineOfSightFromPosToPosWithAgentMargin(0.0f, -1.0f, mActor, pos, end, &end,
                                                            -1);
    return sead::Mathf::sqrt(sead::Mathf::square(pos.x - end.x) +
                             sead::Mathf::square(pos.z - end.z));
}

// NON_MATCHING: the direction's address is prepared before the rotation products are evaluated.
void AnmDirectionMove::applyAnimMoveVelocity() {
    if (auto* cc = mActor->getCharacterController()) {
        auto dir = mLocalMoveDir * mDirectionSign;
        dir.rotate(mActor->getMtx());
        act::setCharacterControllerFrontDir(cc, dir);
        act::setCharacterControllerMoveSpeedPerFrame(cc, mMoveSpeed);
    }
}

}  // namespace uking::action
