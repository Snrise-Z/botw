#include "Game/Actor/AI/aiChemicalExplode.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

ChemicalExplode::ChemicalExplode(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChemicalExplode::~ChemicalExplode() = default;

bool ChemicalExplode::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

bool ChemicalExplode::isChangeable() const {
    return false;
}

void ChemicalExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* chemical = mActor->getChemicalStuff();
    if (chemical && chemical->mElementState != ksys::act::ElementState::Ignited) {
        chemical->ignite();
        changeChild("爆破予約", nullptr);
        return;
    }

    changeChild("爆破", nullptr);
}

void ChemicalExplode::calc_() {
    if (!isCurrentChild("爆破")) {
        auto* chemical = mActor->getChemicalStuff();
        if (chemical && chemical->mElementState == ksys::act::ElementState::Ignited) {
            changeChild("爆破", nullptr);
            return;
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("爆破予約"))
            setFailed();
        else
            setFinished();
    }
}

void ChemicalExplode::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChemicalExplode::loadParams_() {}

}  // namespace uking::ai
