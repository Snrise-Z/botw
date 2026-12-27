#pragma once

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/World/worldLightningStrike.h"

namespace ksys::phys {
class SphereRigidBody;
}  // namespace ksys::phys

namespace ksys::world {

class ElementLightningShockwave : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementLightningShockwave, chm::Element)
public:
    ~ElementLightningShockwave() override;

    bool emit(const chm::ElementName& name, sead::Heap* heap) override;
    void emitToWorldMaybe(bool, bool fixed, bool) override;

private:
    phys::SphereRigidBody* mRigidBody;
    LightningStrike mStrike;
};
KSYS_CHECK_SIZE_NX150(ElementLightningShockwave, 0x60);

class ElementLightningFire : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementLightningFire, chm::Element)
public:
    static ElementLightningFire* create(const LightningStrike& strike);
    ~ElementLightningFire() override;

    bool emit(const chm::ElementName& name, sead::Heap* heap) override;
    void emitToWorldMaybe(bool, bool fixed, bool) override;

private:
    phys::SphereRigidBody* mRigidBody;
    LightningStrike mStrike;
};
KSYS_CHECK_SIZE_NX150(ElementLightningFire, 0x60);

ElementLightningFire* createElementLightningFire(chm::World* world, const LightningStrike& strike);

}  // namespace ksys::world
