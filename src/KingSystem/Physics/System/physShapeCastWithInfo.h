#pragma once

#include "KingSystem/Physics/System/physShapeCast.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class SphereRigidBody;
class SystemGroupHandler;

class ShapeCastWithInfo : public ShapeCast {
    SEAD_RTTI_OVERRIDE(ShapeCastWithInfo, ShapeCast)
public:
    ShapeCastWithInfo(RigidBody* body, int num_contact_points, Mode mode,
                      const sead::SafeString& name, LowPriority low_priority);
    ShapeCastWithInfo(RigidBody* body, QueryContactPointInfo* contact_point_info, Mode mode);

    ~ShapeCastWithInfo() override;

    bool executeQuery(WeldClosestPoints weld_closest_points) override;

protected:
    /// Which resources this cast owns and must free on destruction: the contact
    /// point info (bit 0) and/or the sphere body (bit 1).
    enum class Status {
        None = 0,
        Info = 1,
        Sphere = 2,
        InfoAndSphere = 3,
    };

    void doCast(const hkpLinearCastInput& input, hkpCdPointCollector& cast_collector,
                hkpCdPointCollector* start_collector) override;

    Status mStatus = Status::None;
};

class SphereCast : public ShapeCastWithInfo {
    SEAD_RTTI_OVERRIDE(SphereCast, ShapeCastWithInfo)
public:
    SphereCast(ContactLayer layer, GroundHit ground_hit, SystemGroupHandler* group_handler,
               int num_contact_points, Mode mode, const sead::Vector3f& from, float sphere_radius,
               const sead::SafeString& name, LowPriority low_priority);

    ~SphereCast() override;

    void setRadius(float radius);

private:
    SphereRigidBody* mSphere;
};

}  // namespace ksys::phys
