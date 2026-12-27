#pragma once

#include "Game/Actor/actActorObserverBase.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys::chm {
class ElementInstance;
}  // namespace ksys::chm

namespace ksys::act {
namespace ai {
class ActionBase;
}  // namespace ai
}  // namespace ksys::act

namespace uking::act {

/// Observer that additionally watches the chemical element rigid bodies that touch the owner.
class ChemicalElementObserver : public ActorObserverBase {
public:
    explicit ChemicalElementObserver(ksys::act::ai::ActionBase* owner);
    ~ChemicalElementObserver() override = default;

    bool observeCollisionBody(const CollisionBodyIterator& body) override;
    bool observeContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) override;
    const sead::Buffer<ObserverContactLayer>* getContactLayers() const override;
    bool isValidCollisionBody(const CollisionBodyIterator& body) override;
    bool isValidContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) override;

    /// Called for every chemical element instance that the observer collides with. Returns
    /// whether the observation pass should stop; subclasses react to the element and set their
    /// own state in an override.
    virtual bool observeElementMaybe(ksys::chm::ElementInstance* instance);

protected:
    // 0x18: the single contact layer the observer reports (SensorChemicalElement).
    sead::Buffer<ObserverContactLayer> mContactLayers;
    // 0x28
    ObserverContactLayer mContactLayer;
};
KSYS_CHECK_SIZE_NX150(ChemicalElementObserver, 0x30);

}  // namespace uking::act
