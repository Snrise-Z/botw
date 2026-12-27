#include "Game/Actor/AI/aiSandwormBlownOff.h"

#include "Game/Actor/actSandworm.h"

namespace uking::ai {

SandwormBlownOff::SandwormBlownOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormBlownOff::~SandwormBlownOff() = default;

bool SandwormBlownOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormBlownOff::enter_(ksys::act::ai::InlineParamPack*) {
    changeChild("先行動");
}

void SandwormBlownOff::leave_() {
    if (auto* worm = sead::DynamicCast<act::Sandworm>(mActor))
        worm->setGroundClothReactionActive(false);
}

bool SandwormBlownOff::isFinished() const {
    return Ai::isFinished() || (isCurrentChild("後攻撃") && getCurrentChild()->isFinished());
}

void SandwormBlownOff::loadParams_() {
    getStaticParam(&mBlownOffTimer_s, "BlownOffTimer");
}

}  // namespace uking::ai
