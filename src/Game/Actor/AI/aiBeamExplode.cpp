#include "Game/Actor/AI/aiBeamExplode.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

BeamExplode::BeamExplode(const InitArg& arg) : SimpleBeamExplode(arg) {}

BeamExplode::~BeamExplode() = default;

bool BeamExplode::init_(sead::Heap* heap) {
    return SimpleBeamExplode::init_(heap);
}

void BeamExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleBeamExplode::enter_(params);
}

void BeamExplode::calc_() {
    SimpleBeamExplode::calc_();

    auto* child = getCurrentChild();
    if (!child)
        return;
    if (!child->isFinished() && !child->isFailed() && !child->isChangeable())
        return;

    if (isCurrentChild("爆発"))
        SimpleBeamExplode::changeToPostProcess();
}

void BeamExplode::leave_() {
    SimpleBeamExplode::leave_();
}

void BeamExplode::loadParams_() {
    SimpleBeamExplode::loadParams_();
}

void BeamExplode::onPreImpactEnd() {
    SimpleBeamExplode::removeRigidBodyFromWorld();

    if (auto* chemical = mActor->getChemicalStuff())
        chemical->ignite();

    changeToExplode();
}

void BeamExplode::changeToExplode() {
    changeChild("爆発", nullptr);
}

}  // namespace uking::ai
