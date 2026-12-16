#include "Game/Actor/AI/aiDungeonMoveTag.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonMoveTag::DungeonMoveTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool DungeonMoveTag::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonMoveTag::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = *mInitDgnMoveDis_m > 0.0f ? AtDestination : AtInitial;
    changeChild("待機");
    mPrevBasicSig = false;
}

void DungeonMoveTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler tests the two state transitions on child finish in the opposite
// order and schedules the floating point subtraction and the inline parameter pack differently.
void DungeonMoveTag::calc_() {
    auto* actor = mActor;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("移動"))
            return;

        switch (mState) {
        case MovingToInitial:
            mState = AtInitial;
            break;
        case MovingToDestination:
            mState = AtDestination;
            break;
        default:
            break;
        }

        changeChild("待機");
        return;
    }

    if (!child->isChangeable())
        return;

    if (mPrevBasicSig == actor->checkBasicSig())
        return;
    mPrevBasicSig = actor->checkBasicSig();

    f32 move_dis;
    switch (mState) {
    case AtDestination:
    case MovingToDestination:
        mState = MovingToInitial;
        move_dis = 0.0f;
        break;
    case AtInitial:
    case MovingToInitial:
        mState = MovingToDestination;
        move_dis = *mMoveDis_m;
        break;
    default:
        move_dis = -0.0f;
        break;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(move_dis - *mInitDgnMoveDis_m, "DynMoveDis", -1);
    changeChild("移動", &pack);
}

void DungeonMoveTag::loadParams_() {
    getMapUnitParam(&mInitDgnMoveDis_m, "InitDgnMoveDis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
}

}  // namespace uking::ai
