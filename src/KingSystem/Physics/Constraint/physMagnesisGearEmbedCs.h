#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

class hkpCogWheelConstraintData;

namespace ksys::phys {

class RigidBody;
class StaticCompoundRigidBodyGroup;

/// The cogwheel constraint that attaches a magnesis gear to the actor that embeds it.
class MagnesisGearEmbedCs : public Constraint {
    SEAD_RTTI_OVERRIDE(MagnesisGearEmbedCs, Constraint)
public:
    /// Parameters used to create a cogwheel constraint.
    struct Param {
        /// The two bodies that the cogwheel connects.
        RigidBody* mBodyA = nullptr;                         // 0x00
        RigidBody* mBodyB = nullptr;                         // 0x08
        StaticCompoundRigidBodyGroup* mBodyGroup = nullptr;  // 0x10
        /// Whether the constraint can break (shared parameter prefix of FixedCs).
        bool _18 = true;   // 0x18
        bool _19 = false;  // 0x19
        /// Impulse at which the constraint breaks, used when _19 is set.
        f32 _1c = 10.0f;  // 0x1c
        bool _20 = true;  // 0x20
        /// The cogwheel transforms and the contact points and rotation axes of its two bodies
        /// in world space.
        sead::Matrix34f mMtxA = sead::Matrix34f::ident;   // 0x24
        sead::Matrix34f mMtxB = sead::Matrix34f::ident;   // 0x54
        sead::Vector3f mContactA = sead::Vector3f::zero;  // 0x84
        sead::Vector3f mContactB = sead::Vector3f::zero;  // 0x90
        sead::Vector3f mAxisA = sead::Vector3f::ez;       // 0x9c
        sead::Vector3f mAxisB = sead::Vector3f::ez;       // 0xa8
        /// The radii of the two cogwheels.
        f32 mRadiusA = 1.0f;  // 0xb4
        f32 mRadiusB = 1.0f;  // 0xb8
    };

    static MagnesisGearEmbedCs* make(const Param& param, sead::Heap* heap);

    /// Sets the cogwheel's transforms and the contact points and rotation axes of its two bodies
    /// in world space.
    void setInWorldSpace(const sead::Matrix34f& mtxA, const sead::Matrix34f& mtxB,
                         const sead::Vector3f& contactA, const sead::Vector3f& axisA,
                         const sead::Vector3f& contactB, const sead::Vector3f& axisB, f32 radiusA,
                         f32 radiusB);

private:
    // The rest of Constraint's layout is not modelled yet, so keep the Havok
    // constraint data pointer at its original offset.
    u8 _58[0x60];                                // 0x58
    hkpCogWheelConstraintData* mData = nullptr;  // 0xb8
};

KSYS_CHECK_SIZE_NX150(MagnesisGearEmbedCs, 0xc0);

}  // namespace ksys::phys
