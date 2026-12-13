#include "Game/RayCastHelper.h"

namespace uking {

RayCastHelper::RayCastHelper(ksys::phys::GroundHit ground_hit) : mQuery(nullptr, ground_hit) {}
RayCastHelper::~RayCastHelper() = default;

bool RayCastHelper::cast() {
    return mQuery.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

void RayCastHelper::setStart(const sead::Vector3f& start) {
    mQuery.setStart(start);
    mStart = start;
}

void RayCastHelper::setEnd(const sead::Vector3f& end) {
    mQuery.setEnd(end);
    mEnd = end;
}

void RayCastHelper::getHitPosition(sead::Vector3f* position) const {
    mQuery.getHitPosition(position);
}

void RayCastHelper::getHitNormal(sead::Vector3f* normal) const {
    mQuery.getHitNormal(normal);
}

void RayCastHelper::enableGroundLayers() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityTree);
}

void RayCastHelper::enableWaterLayer() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityWater);
}

void RayCastHelper::enableAimTargetLayers() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityNPC);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityRope);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityTree);
}

void RayCastHelper::enableCharacterAndObjectLayers() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityPlayer);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityNPC);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);
}

void RayCastHelper::enableGroundTreeObjectLayers() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityTree);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityObject);
}

void RayCastHelper::enableGroundTreeObjectWaterLayers() {
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGround);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityTree);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityObject);
    mQuery.enableLayer(ksys::phys::ContactLayer::EntityWater);
}

}  // namespace uking
