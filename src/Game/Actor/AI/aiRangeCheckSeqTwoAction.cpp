#include "Game/Actor/AI/aiRangeCheckSeqTwoAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RangeCheckSeqTwoAction::RangeCheckSeqTwoAction(const InitArg& arg) : SeqTargetTwoAction(arg) {}

RangeCheckSeqTwoAction::~RangeCheckSeqTwoAction() = default;

bool RangeCheckSeqTwoAction::init_(sead::Heap* heap) {
    return SeqTargetTwoAction::init_(heap);
}

// NON_MATCHING: only the order in which the target position, the actor position and the static
// params are loaded into registers differs.
void RangeCheckSeqTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 dx = mTargetPos_d->x - actor_pos.x;
    const f32 dz = mTargetPos_d->z - actor_pos.z;
    const f32 dist_sq = dx * dx + dz * dz;
    const f32 range_sq = *mRange_s * *mRange_s;

    bool far;
    if (*mCheckFar_s)
        far = dist_sq > range_sq;
    else
        far = dist_sq < range_sq;

    ksys::act::ai::InlineParamPack pack;
    if (far) {
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("後行動", &pack);
    } else {
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("先行動", &pack);
    }
}

void RangeCheckSeqTwoAction::calc_() {
    SeqTargetTwoAction::calc_();
}

void RangeCheckSeqTwoAction::leave_() {
    SeqTargetTwoAction::leave_();
}

void RangeCheckSeqTwoAction::loadParams_() {
    SeqTargetTwoAction::loadParams_();
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mCheckFar_s, "CheckFar");
}

}  // namespace uking::ai
