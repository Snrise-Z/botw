#include "Game/Actor/AI/aiDungeonMoveTagCont.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonMoveTagCont::DungeonMoveTagCont(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonMoveTagCont::~DungeonMoveTagCont() = default;

bool DungeonMoveTagCont::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonMoveTagCont::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = AtInitial;
    changeChild("待機");
    mPrevBasicSig = false;
}

void DungeonMoveTagCont::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler tests the two state transitions on child finish in the opposite
// order, keeps one fewer floating point value live and schedules the inline parameter pack
// differently; the frame is 16 bytes smaller as a result.
void DungeonMoveTagCont::calc_() {
    auto* actor = mActor;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("待機"))
            return;

        switch (mState) {
        case Returning:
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

    if (mState == Returning)
        return;

    if (actor->checkGimmickSuccessSignal()) {
        mState = Returning;
        mPrevBasicSig = false;
        changeToReturnChild(*mReturnDisFromCurrentPos_m, *mReturnSpeedFromCurrentPos_m);
        return;
    }

    if (mPrevBasicSig == actor->checkBasicSig())
        return;
    mPrevBasicSig = actor->checkBasicSig();

    if (mState == MovingToDestination) {
        mState = AtInitial;
        changeChild("待機");
        return;
    }

    if (mState != AtInitial)
        return;

    mState = MovingToDestination;
    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(*mMoveDis_m, "DynMoveDis", -1);
    changeChild("移動", &pack);
}

void DungeonMoveTagCont::changeToReturnChild(f32 dis, f32 speed) {
    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(dis, "DynMoveDis", -1);
    pack.addFloat(speed, "DynMoveSpeed", -1);
    changeChild("戻る", &pack);
}

void DungeonMoveTagCont::loadParams_() {
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReturnDisFromCurrentPos_m, "ReturnDisFromCurrentPos");
    getMapUnitParam(&mReturnSpeedFromCurrentPos_m, "ReturnSpeedFromCurrentPos");
}

}  // namespace uking::ai
