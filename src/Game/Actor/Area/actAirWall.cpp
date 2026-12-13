#include "Game/Actor/Area/actAirWall.h"

#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAirWall.h"

namespace uking::act {

AirWall::~AirWall() = default;

AirWall* AirWall::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) AirWall(arg);
}

void AirWall::preDelete2_(const PreDeleteArg& arg) {
    AreaActor::preDelete2_(arg);
    mColBodySetupOverride = nullptr;
}

void AirWall::setColBodySetupOverride(sead::IDelegate1<ksys::phys::RigidBody*>* delegate) {
    mColBodySetupOverride = delegate;
    resetCollisionSetUp();
}

void AirWall::setMaterialMaskOverride(sead::IDelegate* delegate) {
    mMaterialMaskOverride = delegate;
    resetCollisionSetUp();
}

void AirWall::setUpColBody(ksys::phys::RigidBody* body) {
    AreaActor::setUpColBody(body);
    body->setContactNone();

    if (mColBodySetupOverride) {
        mColBodySetupOverride->invoke(body);
        return;
    }

    u32 mask = ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::Camera);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitPlayer);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitEnemy);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::CameraBody);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::IK);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Grudge);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::LineOfSight);
    body->setGroundHitMask(body->getContactLayer(), mask);
}

void AirWall::setUpMaterialMask() {
    if (mMaterialMaskOverride) {
        mMaterialMaskOverride->invoke();
        return;
    }

    ksys::phys::MaterialMask mask(static_cast<u32>(ksys::phys::Material::AirWall));
    applyMaterialMask(mask);
}

void AirWall::setUpContactLayers() {
    if (auto* collision_info = mCollisionInfo) {
        collision_info->enableLayer(ksys::phys::ContactLayer::EntityPlayer);
        collision_info->enableLayer(ksys::phys::ContactLayer::EntityNPC);
    }

    if (auto* contact_point_info = mContactPointInfo) {
        contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityPlayer);
        contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityNPC);
    }
}

ksys::phys::ContactLayer AirWall::getContactLayer() const {
    const ksys::act::ActorParam* param = getParam();
    if (param) {
        const auto* gparam = param->getRes().mGParamList;
        if (gparam) {
            const auto* air_wall = gparam->get<ksys::res::GParamListObjType::AirWall>();
            if (air_wall) {
                if (air_wall->mLayer.ref() == "Ground")
                    return ksys::phys::ContactLayer::EntityGround;
            }
        }
    }

    return ksys::phys::ContactLayer::EntityAirWall;
}

}  // namespace uking::act
