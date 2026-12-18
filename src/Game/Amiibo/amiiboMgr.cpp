#include "Game/Amiibo/amiiboMgr.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking {

// NON_MATCHING: the compiler merges the stores of the x and y components of the miss position
// into one pair store, while the original stores all three components separately; the generated
// code is otherwise identical.
bool AmiiboMgr::raycastAmiiboDropSurface(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                         const sead::Vector3f& start,
                                         const sead::Vector3f& displacement, f32 scale) {
    ksys::phys::RayCastBodyQuery query(
        act::getSystemGroupHandlerFromProcLink(&act::PlayerInfo::getSomeProcLink(),
                                               ksys::phys::ContactLayerType::Entity),
        ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityTree);
    query.enableLayer(ksys::phys::ContactLayer::EntityWater);
    query.enableLayer(ksys::phys::ContactLayer::EntityAirWall);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);

    query.setStartAndDisplacementScaled(start, displacement, scale);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);

    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        // No surface was found, so drop the item onto the end of the ray instead.
        *hit_pos = start + displacement * scale;
        *hit_normal = displacement;
        return false;
    }

    query.getHitPosition(hit_pos);
    query.getHitNormal(hit_normal);
    return true;
}

// SEAD_SINGLETON_DISPOSER_IMPL also generates createInstance and deleteInstance. createInstance
// is not decompiled yet (its function list entry stays unchecked) because it inlines the
// constructor, which depends on the complete class layout.
SEAD_SINGLETON_DISPOSER_IMPL(AmiiboMgr)

}  // namespace uking
