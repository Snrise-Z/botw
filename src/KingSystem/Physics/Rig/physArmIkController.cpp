#include "KingSystem/Physics/Rig/physArmIkController.h"

namespace ksys::phys {

static inline void addArmLayers(LayerMaskBuilder& layers) {
    layers.addLayer(ContactLayer::EntityObject);
    layers.addLayer(ContactLayer::EntityGround);
    layers.addLayer(ContactLayer::EntityGroundRough);
    layers.addLayer(ContactLayer::EntityGroundObject);
    layers.addLayer(ContactLayer::EntityTree);
}

ArmIkController::ArmIkController() : IkControllerBase(0) {
    addArmLayers(mLayers);
    mWeightRate = 0.2f;
}

ArmIkController::~ArmIkController() = default;

ArmSpineIkController::ArmSpineIkController() : IkControllerBase(0) {
    addArmLayers(mLayers);
    mWeightRate = 0.2f;
}

ArmSpineIkController::~ArmSpineIkController() = default;

}  // namespace ksys::phys
