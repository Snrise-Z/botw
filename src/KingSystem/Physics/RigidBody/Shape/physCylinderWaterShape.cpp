#include "KingSystem/Physics/RigidBody/Shape/physCylinderWaterShape.h"
#include <Havok/Common/Base/Types/Geometry/Aabb/hkAabb.h>
#include <Havok/Common/Base/Types/Geometry/Aabb/hkAabbUtil.h>
#include <Havok/Common/Base/Types/Geometry/Sphere/hkSphere.h>
#include <Havok/Physics2012/Collide/Agent/Collidable/hkpCdBody.h>
#include <Havok/Physics2012/Collide/Query/hkpRayHitCollector.h>
#include <Havok/Physics2012/Collide/Shape/HeightField/hkpHeightFieldShape.h>
#include <Havok/Physics2012/Collide/Shape/Query/hkpShapeRayCastOutput.h>
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::phys {

static void addAabb(const hkTransform localToWorld, const hkVector4& halfExtents, hkAabb& aabbOut) {
    hkVector4f x, y, z;
    x.setMul(halfExtents.getComponent<0>(), localToWorld.getRotation().getColumn<0>());
    y.setMul(halfExtents.getComponent<1>(), localToWorld.getRotation().getColumn<1>());
    z.setMul(halfExtents.getComponent<2>(), localToWorld.getRotation().getColumn<2>());

    hkVector4f max;
    max.setAdd(x, y);
    max.add(z);
    aabbOut.m_min.add(max);
    aabbOut.m_max.add(max);
}

class alignas(16) HavokCylinderWaterShape : public hkpHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(HavokCylinderWaterShape)

    HavokCylinderWaterShape() : hkpHeightFieldShape(hkcdShapeType::HEIGHT_FIELD) {}

    void setRadius(float radius) { m_radius = radius; }

    void getAabb(const hkTransform& localToWorld, hkReal tolerance,
                 hkAabb& aabbOut) const override {
        hkVector4 half_extents(m_height / 2, m_radius / 2, m_radius / 2);
        hkAabbUtil::calcAabb(localToWorld, half_extents, tolerance, aabbOut);

        hkVector4 half_extents2(0, -m_radius / 2, m_radius / 2);
        addAabb(localToWorld, half_extents2, aabbOut);
    }

    // NON_MATCHING: register allocation and instruction scheduling differ; the slab and cylinder
    // calculations are reassociated and the horizontal reductions are folded differently.
    hkBool castRay(const hkpShapeRayCastInput& input,
                   hkpShapeRayCastOutput& output) const override {
        const hkVector4f half_extents(m_height / 2, m_radius / 2, m_radius / 2, 0);
        const hkVector4f center(0, -m_radius / 2, m_radius / 2, 0);

        hkVector4f rel_from;
        rel_from.setSub(input.m_from, center);
        hkVector4f rel_to;
        rel_to.setSub(input.m_to, center);
        hkVector4f dir;
        dir.setSub(rel_to, rel_from);
        dir.setW(hkSimdReal::getConstant<HK_QUADREAL_1>());

        const hkVector4fComparison dir_is_zero = dir.equalZero();
        hkVector4f dir_unzeroed;
        dir_unzeroed.setSelect(dir_is_zero, hkVector4f::zero(), dir);
        dir_unzeroed.mul(dir.getW());

        hkVector4f rel_to_clamped;
        rel_to_clamped.setAdd(rel_from, dir_unzeroed);

        hkVector4f neg_half_extents;
        neg_half_extents.setNeg<4>(half_extents);
        neg_half_extents.setW(hkSimdReal::getConstant<HK_QUADREAL_0>());

        // Reject segments that are entirely outside the same slab.
        hkVector4fComparison both_outside_a;
        both_outside_a.setAnd(rel_to_clamped.greaterEqual(half_extents),
                              rel_from.greaterEqual(half_extents));
        hkVector4fComparison both_outside_b;
        both_outside_b.setAnd(neg_half_extents.greaterEqual(rel_to_clamped),
                              neg_half_extents.greaterEqual(rel_from));
        hkVector4fComparison both_outside;
        both_outside.setOr(both_outside_a, both_outside_b);
        if (both_outside.anyIsSet(hkVector4fComparison::MASK_XYZ))
            return false;

        hkVector4fComparison from_outside;
        from_outside.setOr(rel_from.greaterEqual(half_extents),
                           neg_half_extents.greaterEqual(rel_from));
        if (!from_outside.anyIsSet(hkVector4fComparison::MASK_XYZ))
            return false;

        hkVector4f plus;
        plus.setAdd(half_extents, rel_from);
        hkVector4f minus;
        minus.setSub(half_extents, rel_from);

        hkVector4f denom;
        denom.setSelect(dir_is_zero, hkVector4f::getConstant<HK_QUADREAL_EPS>(), dir);
        hkVector4f recip;
        recip.setReciprocal(denom);

        hkVector4f ta;
        ta.setMul(plus, recip);
        hkVector4f neg_ta;
        neg_ta.setNeg<4>(ta);
        hkVector4f tb;
        tb.setMul(minus, recip);

        hkVector4f t_enter;
        t_enter.setMin(neg_ta, tb);
        hkVector4f t_exit;
        t_exit.setMax(neg_ta, tb);

        hkVector4f entry;
        entry.setSelect(dir_is_zero, hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>(), t_enter);
        hkVector4f exit;
        exit.setSelect(dir_is_zero, hkVector4f::getConstant<HK_QUADREAL_MAX>(), t_exit);

        hkSimdReal t_min = entry.getX();
        t_min.setMax(t_min, entry.getY());
        t_min.setMax(t_min, entry.getZ());
        hkSimdReal t_max = exit.getX();
        t_max.setMin(t_max, exit.getY());
        t_max.setMin(t_max, exit.getZ());

        const hkSimdReal hit_fraction = output.m_hitFraction;

        // The ray must enter in front of the start and before the current hit.
        hkVector4fComparison valid = hit_fraction.greater(t_min);
        valid.setAnd(valid, t_min.greaterEqualZero());
        valid.setAnd(valid, t_max.greaterEqual(t_min));
        if (!valid.anyIsSet(hkVector4fComparison::MASK_XY))
            return false;

        hkVector4f entry_broadcast;
        entry_broadcast.setAll(t_min);
        const hkVector4fComparison entry_is_min = entry.equal(entry_broadcast);
        const int axis = entry_is_min.getIndexOfFirstSetBit();

        hkVector4f face_normal;
        switch (axis) {
        case 0:
            face_normal.set(1, 0, 0, 0);
            break;
        case 1:
            face_normal.set(0, 1, 0, 0);
            break;
        case 2:
            face_normal.set(0, 0, 1, 0);
            break;
        default:
            face_normal.setAll(1.0f / 255.0f);
            break;
        }
        face_normal.setFlipSign(face_normal, tb.greater(neg_ta));

        const hkSimdReal side_dot = face_normal.dot<3>(hkVector4f(0, 1, 1, 0));
        if (side_dot.val() < 0.5f) {
            // The ray enters through a cap.
            if (entry_is_min.anyIsSet(hkVector4fComparison::MASK_X))
                output.m_hitFraction = t_min.val();
            output.m_normal = face_normal;
            output.setKey(HK_INVALID_SHAPE_KEY);
            return true;
        }

        // The ray enters through the curved surface; solve the quadratic for
        // the intersection with the infinite cylinder.
        hkVector4f axis_origin(0, -m_radius, 0, 0);
        hkVector4f from_local;
        from_local.setSub(input.m_from, axis_origin);

        const hkSimdReal py = from_local.getY();
        const hkSimdReal pz = from_local.getZ();
        const hkSimdReal dy = dir.getY();
        const hkSimdReal dz = dir.getZ();

        const hkSimdReal a = dy * dy + dz * dz;
        const hkSimdReal b = (py * dy + pz * dz) * hkSimdReal(2.0f);
        const hkSimdReal c = py * py + pz * pz - hkSimdReal(m_radius) * hkSimdReal(m_radius);

        const hkSimdReal disc = b * b - a * c * hkSimdReal(4.0f);
        if (disc.isLessZero())
            return false;

        const hkSimdReal sqrt_disc = disc.sqrt();
        const hkSimdReal inv_2a = (a * hkSimdReal(2.0f)).reciprocal();
        hkSimdReal side_t0 = (-b - sqrt_disc) * inv_2a;
        hkSimdReal side_t1 = (-b + sqrt_disc) * inv_2a;
        hkSimdReal side_min = side_t0;
        side_min.setMin(side_min, side_t1);
        hkSimdReal side_max = side_t0;
        side_max.setMax(side_max, side_t1);

        // Limit the hit to the extent of the cylinder.
        hkSimdReal cap_min;
        hkSimdReal cap_max;
        if (dir.getX().isEqualZero()) {
            cap_min = hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>();
            cap_max = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        } else {
            const hkSimdReal cap_t0 = (hkSimdReal(m_height) - from_local.getX()) / dir.getX();
            const hkSimdReal cap_t1 = (-hkSimdReal(m_height) - from_local.getX()) / dir.getX();
            cap_min = cap_t0;
            cap_min.setMin(cap_min, cap_t1);
            cap_max = cap_t0;
            cap_max.setMax(cap_max, cap_t1);
        }

        hkSimdReal entry_t = side_min;
        entry_t.setMax(entry_t, cap_min);
        hkSimdReal exit_t = side_max;
        exit_t.setMin(exit_t, cap_max);

        if (entry_t.isLessZero())
            return false;
        if (!hit_fraction.isGreater(entry_t))
            return false;
        if (exit_t.isLess(entry_t))
            return false;

        hkVector4f hit_pos(0, py.val() + entry_t.val() * dy.val(),
                           pz.val() + entry_t.val() * dz.val(), 0);
        hit_pos.normalize<3>();

        output.m_normal = hit_pos;
        output.m_hitFraction = entry_t.val();
        output.setKey(HK_INVALID_SHAPE_KEY);
        return true;
    }

    void castRayWithCollector(const hkpShapeRayCastInput& input, const hkpCdBody& cdBody,
                              hkpRayHitCollector& collector) const override {
        hkpShapeRayCastOutput output;
        output.m_hitFraction = collector.m_earlyOutHitFraction;
        if (castRay(input, output)) {
            output.m_normal._setRotatedDir(cdBody.getTransform().getRotation(), output.m_normal);
            collector.addRayHit(cdBody, output);
        }
    }

    // NON_MATCHING: register allocation and instruction scheduling differ; the dummy sphere is
    // loaded from the constant pool instead of being materialized with immediate moves.
    void collideSpheres(const CollideSpheresInput& input,
                        SphereCollisionOutput* outputArray) const override {
        auto* sphere = input.m_spheres;
        const hkSphere dummy({0, 1, 0}, hkSimdReal::getConstant<HK_QUADREAL_MAX>());

        for (int i = input.m_numSpheres - 1; i >= 0; --i) {
            const hkSimdFloat32 radius = sphere->getRadiusSimdReal();
            const hkSimdFloat32 tolerance = input.m_tolerance;
            const hkSimdFloat32 radius_and_tolerance = radius + tolerance;

            // Reject spheres that are outside the cylinder's bounding box, expanded by the
            // sphere's radius and the tolerance.
            hkVector4f half_extents(m_height / 2, m_radius / 2, m_radius / 2, 0);
            half_extents.add(radius_and_tolerance);

            hkVector4f center(0, -m_radius / 2, m_radius / 2);
            hkVector4f rel_pos;
            rel_pos.setSub(sphere->getPositionAndRadius(), center);
            rel_pos.setAbs(rel_pos);

            hkVector4f out = dummy.getPositionAndRadius();
            if (!rel_pos.greater(half_extents).anyIsSet(hkVector4fComparison::MASK_XYZ)) {
                // Surface normal in the YZ plane and the separation along it.
                hkVector4f dir = sphere->getPositionAndRadius();
                dir.setY(dir(1) + m_radius);
                dir.zeroComponent<0>();
                dir.setMax(hkVector4f::zero(), dir);

                const hkSimdFloat32 dist_sq = dir.lengthSquared<3>();
                const hkSimdFloat32 inv_dist = dist_sq.sqrtInverse();

                hkVector4f normal;
                normal.setMul(dir, inv_dist);

                const hkSimdFloat32 dist = dist_sq * inv_dist;
                normal.setW(dist - radius_and_tolerance - tolerance);
                out = normal;
            }

            *outputArray = out;
            ++sphere;
            ++outputArray;
        }
    }

    void castSphere(const hkpSphereCastInput& input, const hkpCdBody& cdBody,
                    hkpRayHitCollector& collector) const override {}

    float m_height = 1.0;
    float m_radius = 1.0;
};

CylinderWaterShape* CylinderWaterShape::make(const CylinderShapeParam& param, sead::Heap* heap) {
    void* storage = util::allocStorage<HavokCylinderWaterShape>(heap);
    if (!storage)
        return nullptr;

    auto* hk_shape = new (storage) HavokCylinderWaterShape;
    return new (heap) CylinderWaterShape(param, hk_shape);
}

CylinderWaterShape::CylinderWaterShape(const CylinderShapeParam& param,
                                       HavokCylinderWaterShape* shape)
    : mMaterialMask(param.common.getMaterialMask()), mHavokShape(shape) {
    if (param.common.item_code_disable_stick)
        mMaterialMask.getData().setCustomFlag(MaterialMaskData::CustomFlag::_0);

    setMaterialMask(mMaterialMask);
    mHavokShape->setRadius(param.radius);
    mHavokShape->m_height = param.vertex_a.x;
}

CylinderWaterShape::~CylinderWaterShape() {
    util::deallocateObjectUnsafe(mHavokShape);
}

void CylinderWaterShape::setMaterialMask(const MaterialMask& mask) {
    mMaterialMask = mask;
    if (mHavokShape)
        mHavokShape->setUserData(mask.getRawData());
}

bool CylinderWaterShape::setRadius(float radius) {
    if (!mHavokShape)
        return false;

    if (mHavokShape->m_radius == radius)
        return false;

    mHavokShape->m_radius = radius;
    mFlags.set(Flag::Dirty);
    return true;
}

bool CylinderWaterShape::setHeight(float height) {
    if (mHavokShape->m_height == height)
        return false;

    mHavokShape->m_height = height;
    mFlags.set(Flag::Dirty);
    return true;
}

CylinderWaterShape* CylinderWaterShape::clone(sead::Heap* heap) const {
    CylinderShapeParam param;
    param.radius = getRadius();
    param.vertex_a.x = getHeight();
    auto* cloned = make(param, heap);
    cloned->setMaterialMask(mMaterialMask);
    return cloned;
}

float CylinderWaterShape::getRadius() const {
    return mHavokShape->m_radius;
}

float CylinderWaterShape::getHeight() const {
    return mHavokShape->m_height;
}

float CylinderWaterShape::getVolume() const {
    return getHeight() * (sead::Mathf::piHalf() * getRadius() * getRadius());
}

hkpShape* CylinderWaterShape::getHavokShape() {
    return mHavokShape;
}

const hkpShape* CylinderWaterShape::getHavokShape() const {
    return mHavokShape;
}

const hkpShape* CylinderWaterShape::updateHavokShape() {
    if (mFlags.isOn(Flag::Dirty)) {
        // Nothing to do.
        mFlags.reset(Flag::Dirty);
    }
    return nullptr;
}

void CylinderWaterShape::setScale(float scale) {
    setRadius(getRadius() * scale);
    setHeight(getHeight() * scale);
}

}  // namespace ksys::phys
