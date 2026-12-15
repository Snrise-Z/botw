#include "Game/Actor/AI/aiSeqGroundHit.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SeqGroundHit::SeqGroundHit(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqGroundHit::~SeqGroundHit() = default;

bool SeqGroundHit::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqGroundHit::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("空中", params);
}

void SeqGroundHit::calc_() {
    if (!isCurrentChild("空中"))
        return;

    auto* child = getCurrentChild();
    if (*mIsCheckChangeable_s && !child->isChangeable())
        return;

    if (isGroundHitConditionMet() || child->isFinished() || child->isFailed())
        changeChild("地上");
}

bool SeqGroundHit::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!getCurrentChild()->isFailed())
        return false;
    if (isCurrentChild("地上"))
        return true;
    return *mIsNoHitEnd_s;
}

bool SeqGroundHit::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!getCurrentChild()->isFinished())
        return false;
    if (isCurrentChild("地上"))
        return true;
    return *mIsNoHitEnd_s;
}

// NON_MATCHING: pure codegen difference. The boolean result is accumulated in a register and moved
// to the return register at a shared epilogue, instead of branching to a constant-return block as
// in the original; the calls, conditions and values are identical.
bool SeqGroundHit::isGroundHitConditionMet() const {
    auto* actor = mActor;
    switch (*mCheckType_s) {
    case 0:
        return uking::act::isBgGroundHit(actor, false);
    case 1:
        return uking::act::hasBodyHitsForActor(actor, true) ||
               uking::act::isBgGroundHit(actor, true) || uking::act::hasSteepContact(actor, true) ||
               actor->getInWater().load();
    case 2:
        return actor->getInWater().load();
    case 3:
        return uking::act::isBgGroundHit(actor, true) || uking::act::hasSteepContact(actor, true) ||
               actor->getInWater().load();
    case 4:
        return uking::act::isBgGroundHit(actor, true) || uking::act::hasSteepContact(actor, true);
    default:
        return false;
    }
}

void SeqGroundHit::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqGroundHit::loadParams_() {
    getStaticParam(&mCheckType_s, "CheckType");
    getStaticParam(&mIsCheckChangeable_s, "IsCheckChangeable");
    getStaticParam(&mIsNoHitEnd_s, "IsNoHitEnd");
}

}  // namespace uking::ai
