#include "Game/Actor/Horse/AI/aiHorseNatureSelectAI.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseNatureSelectAI::HorseNatureSelectAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseNatureSelectAI::~HorseNatureSelectAI() = default;

bool HorseNatureSelectAI::isFailed() const {
    auto* child = getCurrentChild();
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!child)
        return false;
    return child->isFailed();
}

bool HorseNatureSelectAI::isFinished() const {
    auto* child = getCurrentChild();
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!child)
        return false;
    return child->isFinished();
}

bool HorseNatureSelectAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseNatureSelectAI::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* horse = sead::DynamicCast<uking::act::HorseBase>(mActor))
        changeChild(getHorseNatureText(horse->getNature()), params);
    else
        setFailed();
}

void HorseNatureSelectAI::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished())
        setFinished();
    else if (child->isFailed())
        setFailed();
}

void HorseNatureSelectAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseNatureSelectAI::loadParams_() {}

}  // namespace uking::ai
