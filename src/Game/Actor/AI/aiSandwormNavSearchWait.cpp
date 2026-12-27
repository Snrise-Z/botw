#include "Game/Actor/AI/aiSandwormNavSearchWait.h"

#include "Game/Actor/actSandworm.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SandwormNavSearchWait::SandwormNavSearchWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormNavSearchWait::~SandwormNavSearchWait() = default;

bool SandwormNavSearchWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormNavSearchWait::enter_(ksys::act::ai::InlineParamPack*) {
    changeChild("見まわす");
}

// NON_MATCHING: Clang keeps the grounded coordinates in registers across the distance test;
// the original reloads them for the copy into target.
void SandwormNavSearchWait::changeToMoveChild() {
    auto target = *mTargetPos_d;
    if (const auto* worm = sead::DynamicCast<act::Sandworm>(mActor)) {
        const auto grounded = worm->getLastGroundedPos();
        const auto pos = mActor->getMtx().getTranslation();
        const sead::Vector2f delta{pos.x - grounded.x, pos.z - grounded.z};
        if (pos.y + 5.0f > grounded.y && delta.length() > 1.0f)
            target = grounded;
    }

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "TargetPos", -1);
    changeChild("移動", &params);
}

void SandwormNavSearchWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SandwormNavSearchWait::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
