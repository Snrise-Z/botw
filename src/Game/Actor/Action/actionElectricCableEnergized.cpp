#include "Game/Actor/Action/actionElectricCableEnergized.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

ElectricCableEnergized::ElectricCableEnergized(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ElectricCableEnergized::~ElectricCableEnergized() = default;

bool ElectricCableEnergized::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ElectricCableEnergized::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (!actor)
        return;

    if (!mChemical0) {
        mChemical0 = actor->getChemicalObject(0);
        if (!mChemical0)
            return;
    }

    if (!mChemical1)
        mChemical1 = actor->getChemicalObject(1);
}

void ElectricCableEnergized::leave_() {
    ksys::act::ai::Action::leave_();
}

void ElectricCableEnergized::loadParams_() {}

void ElectricCableEnergized::calc_() {
    if (mChemical0 && mChemical1) {
        // The last argument is the pair type; the original passes the literal 5 here.
        if (auto* mgr = ksys::world::Manager::instance())
            mgr->getChemicalMgr()->addPair(mChemical0, mChemical1, 5);

        if (mChemical0->getElementLevel() > 0.0f || mChemical1->getElementLevel() > 0.0f)
            return;

        mChemical0->clearElementLevel();
        mChemical1->clearElementLevel();
        setFinished();
        return;
    }

    if (mChemical0)
        mChemical0->clearElementLevel();
    if (mChemical1)
        mChemical1->clearElementLevel();

    setFinished();
}

}  // namespace uking::action
