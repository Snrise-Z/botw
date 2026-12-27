#include "Game/Actor/actChemicalElementObserver.h"

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Chemical/chmElementUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

namespace {

ksys::chm::ElementInstance* getElementInstance(const ksys::phys::RigidBody* body) {
    if (!body || !body->getUserTag())
        return nullptr;

    const auto* tag = sead::DynamicCast<ksys::chm::ElementUserTag>(body->getUserTag());
    if (!tag || !tag->getElement())
        return nullptr;
    return tag->getElement()->getInstance();
}

}  // namespace

// NON_MATCHING: the compiler orders the two member stores of the base constructor differently
// (the contact layer buffer is written before the contact layer) and does not merge the zeroed
// padding byte into a single store; the logic and all stores are identical. Codegen only.
ChemicalElementObserver::ChemicalElementObserver(ksys::act::ai::ActionBase* owner)
    : ActorObserverBase(owner), mContactLayers(1, &mContactLayer) {
    mContactLayer.layer = ksys::phys::ContactLayer::SensorChemicalElement;
}

bool ChemicalElementObserver::observeCollisionBody(const CollisionBodyIterator& body) {
    auto* instance = getElementInstance(body.body->bodies[1]);
    return observeElementMaybe(instance);
}

bool ChemicalElementObserver::observeContactPoint(
    const ksys::phys::ContactPointInfo::Iterator& point) {
    auto* instance = getElementInstance(point.getPoint()->body_b);
    return observeElementMaybe(instance);
}

const sead::Buffer<ObserverContactLayer>* ChemicalElementObserver::getContactLayers() const {
    return &mContactLayers;
}

bool ChemicalElementObserver::isValidCollisionBody(const CollisionBodyIterator& body) {
    return getElementInstance(body.body->bodies[1]) != nullptr;
}

bool ChemicalElementObserver::isValidContactPoint(
    const ksys::phys::ContactPointInfo::Iterator& point) {
    return getElementInstance(point.getPoint()->body_b) != nullptr;
}

bool ChemicalElementObserver::observeElementMaybe(ksys::chm::ElementInstance* instance) {
    return false;
}

}  // namespace uking::act
