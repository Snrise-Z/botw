#include "Game/Actor/actChemicalElementObserver.h"

namespace uking::act {

// NON_MATCHING: the compiler orders the two member stores of the base constructor differently
// (the contact layer buffer is written before the contact layer) and does not merge the zeroed
// padding byte into a single store; the logic and all stores are identical. Codegen only.
ChemicalElementObserver::ChemicalElementObserver(ksys::act::ai::ActionBase* owner)
    : ActorObserverBase(owner), mContactLayers(1, &mContactLayer) {
    mContactLayer.layer = ksys::phys::ContactLayer::SensorChemicalElement;
}

const sead::Buffer<ObserverContactLayer>* ChemicalElementObserver::getContactLayers() const {
    return &mContactLayers;
}

bool ChemicalElementObserver::observeElementMaybe(ksys::chm::ElementInstance* instance) {
    return false;
}

}  // namespace uking::act
