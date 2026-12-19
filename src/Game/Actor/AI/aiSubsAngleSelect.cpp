#include "Game/Actor/AI/aiSubsAngleSelect.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SubsAngleSelect::SubsAngleSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SubsAngleSelect::~SubsAngleSelect() = default;

bool SubsAngleSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool SubsAngleSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool SubsAngleSelect::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool SubsAngleSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The actor's translation components and the target
// position are loaded in a different order, and the vertical direction component's negation is
// folded into the YRotOnly check (sign flip plus select) instead of a separate negation followed by
// a select. The direction vector, the dot product, the cosine comparison and both child changes are
// identical.
void SubsAngleSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    sead::Vector3f dir = actor->getMtx().getTranslation() - *mTargetPos_d;
    if (*mYRotOnly_s)
        dir.y = 0.0f;
    dir.negate();  // direction from the actor to the target
    dir.normalize();

    if (dir.dot(actor->getMtx().getBase(2)) >= sead::Mathf::cos(*mSubsAngle_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("角度差小", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("角度差大", &pack);
    }
}

// NON_MATCHING: pure codegen difference. As in enter_, the component loads and the negation of the
// vertical direction component are scheduled differently, the factors of the final dot product are
// summed in another order, and the lower-bound comparison uses the unordered form of the
// floating-point "less than" while the original uses the ordered form (same case as
// IAIAttack::isTargetOutsideFrontAngle). The control flow, the child selection and the dynamic
// parameter update are identical.
void SubsAngleSelect::calc_() {
    auto* child = getCurrentChild();
    if (!child->isChangeable() || *mCheckOnce_s) {
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
        return;
    }

    const bool is_small_angle_child = isCurrentChild("角度差小");

    auto* actor = getActor();
    sead::Vector3f dir = actor->getMtx().getTranslation() - *mTargetPos_d;
    if (*mYRotOnly_s)
        dir.y = 0.0f;
    dir.negate();  // direction from the actor to the target
    dir.normalize();
    const f32 dot = dir.dot(actor->getMtx().getBase(2));
    const f32 threshold = sead::Mathf::cos(*mSubsAngle_s);

    if (is_small_angle_child) {
        if (dot >= threshold) {
            child->setDynamicParam(*mTargetPos_d, "TargetPos");
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("角度差大", &pack);
        }
    } else {
        if (dot < threshold) {
            child->setDynamicParam(*mTargetPos_d, "TargetPos");
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("角度差小", &pack);
        }
    }
}

void SubsAngleSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SubsAngleSelect::loadParams_() {
    getStaticParam(&mSubsAngle_s, "SubsAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mYRotOnly_s, "YRotOnly");
}

}  // namespace uking::ai
