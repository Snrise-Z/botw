#include "Game/Actor/AI/aiElectricBall.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

ElectricBall::ElectricBall(const InitArg& arg) : SimpleLiftable(arg) {}

bool ElectricBall::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void ElectricBall::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);
}

void ElectricBall::calc_() {
    SimpleLiftable::calc_();

    auto* actor = mActor;
    const f32 frame = actor->getASList()->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0);

    // The animation is played back as far as the electric ball is charged: the energy of the
    // chemical relative to the target volume scales the frame, and the frame never runs backwards.
    f32 new_frame = 0.0f;
    if (auto* chemical = actor->getChemicalStuff())
        new_frame = frame * (chemical->mEnergy / (*mTargetVol_s / chemical->mVolume));

    new_frame = sead::Mathf::clamp(new_frame, 0.0f, frame);
    actor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setFrame, new_frame);
}

void ElectricBall::leave_() {
    SimpleLiftable::leave_();
}

void ElectricBall::loadParams_() {
    getStaticParam(&mTargetVol_s, "TargetVol");
}

}  // namespace uking::ai
