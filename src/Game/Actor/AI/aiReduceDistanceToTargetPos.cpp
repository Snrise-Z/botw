#include "Game/Actor/AI/aiReduceDistanceToTargetPos.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ReduceDistanceToTargetPos::ReduceDistanceToTargetPos(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReduceDistanceToTargetPos::~ReduceDistanceToTargetPos() = default;

bool ReduceDistanceToTargetPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ReduceDistanceToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToActionChildAtReducedPos();
}

void ReduceDistanceToTargetPos::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ReduceDistanceToTargetPos::loadParams_() {
    getStaticParam(&mDistanceScale_s, "DistanceScale");
    getStaticParam(&mMinReduceDist_s, "MinReduceDist");
    getStaticParam(&mMaxReduceDist_s, "MaxReduceDist");
    getStaticParam(&mMinDist_s, "MinDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: Clang schedules the distance scaling and subtraction earlier relative
// to the loads of the maximum and minimum reductions.
void ReduceDistanceToTargetPos::changeToActionChildAtReducedPos() {
    const auto pos = mActor->getMtx().getTranslation();
    auto dir = *mTargetPos_d;
    dir -= pos;
    const auto distance = dir.normalize();
    auto reduced = distance * *mDistanceScale_s;
    if (*mMaxReduceDist_s >= 0.0f) {
        const auto reduction =
            sead::Mathf::clamp(distance - reduced, *mMinReduceDist_s, *mMaxReduceDist_s);
        reduced = distance - reduction;
    }
    if (reduced < *mMinDist_s)
        reduced = *mMinDist_s;

    const auto target = pos + dir * reduced;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("行動", &pack);
}

}  // namespace uking::ai
