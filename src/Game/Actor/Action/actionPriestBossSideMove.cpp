#include "Game/Actor/Action/actionPriestBossSideMove.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PriestBossSideMove::PriestBossSideMove(const InitArg& arg) : MoveBase(arg) {}

PriestBossSideMove::~PriestBossSideMove() = default;

bool PriestBossSideMove::init_(sead::Heap* heap) {
    return MoveBase::init_(heap);
}

// NON_MATCHING: the side direction stays in a register across the AS name check instead of being
// reloaded from memory.
void PriestBossSideMove::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveBase::enter_(params);

    // RotDir 1 means the direction is picked at random.
    if (*mRotDir_s == 1)
        mRotDir = static_cast<s32>(sead::GlobalRandom::instance()->getU32()) < 0 ? 0 : 2;
    else
        mRotDir = *mRotDir_s;

    if (mASName_s.isEmpty())
        return;

    mActor->getASList()->setObjectValue(9, 0, static_cast<f32>(mRotDir - 1) * 90.0f);
    playAS(mASName_s.cstr(), *mIsIgnoreSame_s, 0, 0, -1.0f);
}

void PriestBossSideMove::leave_() {
    MoveBase::leave_();
}

void PriestBossSideMove::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mRotDir_s, "RotDir");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

void PriestBossSideMove::calc_() {
    MoveBase::calc_();
}

void PriestBossSideMove::getMoveDir(sead::Vector3f* out) {
    if (!out)
        return;

    mActor->getMtx().getBase(*out, 0);
    out->y = 0.0f;
    out->normalize();

    if (mRotDir == 0)
        out->negate();
}

}  // namespace uking::action
