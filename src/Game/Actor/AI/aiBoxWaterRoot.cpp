#include "Game/Actor/AI/aiBoxWaterRoot.h"

#include <algorithm>

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBoxWater.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinderWater.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "aal/Shape.h"

namespace uking::ai {

namespace {

/// Returns the highest Y coordinate reached by the eight corners of a box with the given
/// extents, transformed by @a mtx.
f32 calcMaxY(const sead::Matrix34f& mtx, const sead::Vector3f& extents) {
    f32 max = -sead::Mathf::maxNumber();
    for (s32 i = 0; i < 8; ++i) {
        const f32 x = extents.x * ((i & 1) ? -1.0f : 1.0f);
        const f32 y = extents.y * ((i & 4) ? -1.0f : 1.0f);
        const f32 z = extents.z * ((i & 2) ? -1.0f : 1.0f);
        max = std::max(max, mtx.m[1][0] * x + mtx.m[1][1] * y + mtx.m[1][2] * z + mtx.m[1][3]);
    }
    return max;
}

}  // namespace

// NON_MATCHING: The body pointers and sound handle are cleared before the map parameter pointers.
BoxWaterRoot::BoxWaterRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BoxWaterRoot::~BoxWaterRoot() {
    if (mWaterShape) {
        mWaterShape->destroy();
        mWaterShape = nullptr;
    }
    if (mWaterfallShape) {
        mWaterfallShape->destroy();
        mWaterfallShape = nullptr;
    }

    const auto destroy_body = [this](auto*& body) {
        if (body) {
            mActor->getPhysics()->destroyExtraRigidBody(body);
            body = nullptr;
        }
    };
    destroy_body(mWaterfallCylinder);
    destroy_body(mWaterfallBox);
    destroy_body(mWaterfallBoxSub);
}

void BoxWaterRoot::applyParams() {
    updateWaterBodies();
}

bool BoxWaterRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BoxWaterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    updateWaterBodies();
    ksys::act::ai::Ai::enter_(params);
}

void BoxWaterRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BoxWaterRoot::loadParams_() {
    getMapUnitParam(&mWaterMaterial_m, "WaterMaterial");
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
    getMapUnitParam(&mWaterfallRadius_m, "WaterfallRadius");
    getMapUnitParam(&mWaterfallLength_m, "WaterfallLength");
    getMapUnitParam(&mWaterfallThickness_m, "WaterfallThickness");
    getMapUnitParam(&mWaterfallAngle_m, "WaterfallAngle");
    getMapUnitParam(&mSoundInDoorType_m, "SoundInDoorType");
}

// NON_MATCHING: our compiler fully unrolls and reassociates the eight-corner buoyancy loop
// (the original keeps it rolled and re-reads each body's extents on every iteration), and it
// picks a different stack frame and register allocation. The same bodies, extents, transforms
// and static callees are used.
void BoxWaterRoot::updateWaterBodies() {
    auto* actor = getActor();

    const s32 material_type = *mWaterMaterial_m;
    const auto material = material_type == 2 ? ksys::phys::Material::Lava :
                          material_type == 1 ? ksys::phys::Material::Bog :
                                               ksys::phys::Material::Water;

    f32 buoyancy = -sead::Mathf::maxNumber();
    auto* box = sead::DynamicCast<ksys::phys::BoxWaterRigidBody>(actor->getMainBody());

    if (box) {
        sead::Matrix34f mtx;
        sead::Matrix34f local;

        box->setExtents(actor->getScale());
        box->setTranslate(sead::Vector3f(0.0f, -0.5f * actor->getScale().y, 0.0f));
        box->setFlowSpeedFactor(*mFlowSpeedFactor_m);

        box->setMaterialMask(
            material_type == 4 ?
                ksys::phys::MaterialMask(material, "Water_Hot", ksys::phys::FloorCode::FlowStraight,
                                         ksys::phys::WallCode::None) :
            material_type == 3 ?
                ksys::phys::MaterialMask(material, "Water_Ice", ksys::phys::FloorCode::FlowStraight,
                                         ksys::phys::WallCode::None) :
                ksys::phys::MaterialMask(material, ksys::phys::FloorCode::FlowStraight,
                                         ksys::phys::WallCode::None));

        buoyancy = calcMaxY(actor->getMtx(), box->getExtents());

        if (mWaterShape) {
            mWaterShape->setActorMatrix(actor->getMtx());
            mWaterShape->setVector(actor->getScale());
            mWaterShape->mPositionOffset.set(0.0f, -0.5f * actor->getScale().y, 0.0f);
        }

        if (mWaterfallCylinder) {
            mWaterfallCylinder->setRadius(*mWaterfallRadius_m);
            mWaterfallCylinder->setHeight(box->getExtents().x);
            mWaterfallCylinder->setFlowSpeedFactor(*mFlowSpeedFactor_m);
            mWaterfallCylinder->setMaterialMask(box->getMaterialMask());

            mtx = actor->getMtx();
            mtx.setTranslation(actor->getMtx() *
                               sead::Vector3f(0.0f, 0.0f, 0.5f * box->getExtents().z));

            const f32 height = mWaterfallCylinder->getHeight();
            buoyancy = std::max(buoyancy, calcMaxY(mtx, sead::Vector3f(height, height, height)));

            mWaterfallCylinder->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
            mWaterfallCylinder->addToWorld();
        }

        if (mWaterfallBox) {
            const sead::Vector3f extents(box->getExtents().x, *mWaterfallThickness_m,
                                         *mWaterfallLength_m);
            mWaterfallBox->setExtents(extents);
            mWaterfallBox->setMaterialMask(
                material_type == 4 ? ksys::phys::MaterialMask(material, "Water_Hot",
                                                              ksys::phys::FloorCode::FlowStraight,
                                                              ksys::phys::WallCode::None) :
                material_type == 3 ? ksys::phys::MaterialMask(material, "Water_Ice",
                                                              ksys::phys::FloorCode::Fall,
                                                              ksys::phys::WallCode::None) :
                                     ksys::phys::MaterialMask(material, ksys::phys::FloorCode::Fall,
                                                              ksys::phys::WallCode::None));

            mtx = actor->getMtx();
            const f32 angle = sead::Mathf::deg2rad(*mWaterfallAngle_m);
            local.makeR(sead::Vector3f::ex * angle);
            sead::Vector3f offset =
                local *
                sead::Vector3f(0.0f, *mWaterfallRadius_m - 0.5f * extents.y, 0.5f * extents.z);
            offset.y -= *mWaterfallRadius_m;
            offset.z += 0.5f * box->getExtents().z;
            local.setTranslation(offset);
            mtx.setMul(mtx, local);

            mWaterfallBox->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
            mWaterfallBox->addToWorld();

            buoyancy = std::max(buoyancy, calcMaxY(mtx, mWaterfallBox->getExtents()));

            if (mWaterfallShape) {
                mWaterfallShape->setActorMatrix(mtx);
                mWaterfallShape->setVector(extents);
            }
        }

        if (mWaterfallBoxSub) {
            const f32 radius = *mWaterfallRadius_m;
            const f32 thickness = *mWaterfallThickness_m;
            const sead::Vector3f extents(box->getExtents().x, radius - thickness, 1.0f);
            mWaterfallBoxSub->setExtents(extents);
            mWaterfallBoxSub->setMaterialMask(
                material_type == 4 ? ksys::phys::MaterialMask(material, "Water_Hot",
                                                              ksys::phys::FloorCode::FlowStraight,
                                                              ksys::phys::WallCode::None) :
                material_type == 3 ? ksys::phys::MaterialMask(material, "Water_Ice",
                                                              ksys::phys::FloorCode::Fall,
                                                              ksys::phys::WallCode::None) :
                                     ksys::phys::MaterialMask(material, ksys::phys::FloorCode::Fall,
                                                              ksys::phys::WallCode::None));

            mtx = actor->getMtx();
            const f32 angle = sead::Mathf::deg2rad(*mWaterfallAngle_m);
            local.makeR(sead::Vector3f::ex * angle);
            sead::Vector3f offset =
                local *
                sead::Vector3f(0.0f, radius - 0.5f * extents.y - thickness, 0.5f * extents.z);
            offset.y -= radius;
            offset.z += 0.5f * box->getExtents().z;
            local.setTranslation(offset);
            mtx.setMul(mtx, local);

            mWaterfallBoxSub->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
            mWaterfallBoxSub->addToWorld();

            buoyancy = std::max(buoyancy, calcMaxY(mtx, mWaterfallBoxSub->getExtents()));
        }

        box->setWaterFlowEffectiveRate(*mFlowSpeedFactor_m);
        box->setWaterBuoyancyScale(buoyancy);
    }

    if (mWaterfallCylinder) {
        mWaterfallCylinder->setWaterFlowEffectiveRate(*mFlowSpeedFactor_m);
        mWaterfallCylinder->setWaterBuoyancyScale(buoyancy);
    }
    if (mWaterfallBox) {
        mWaterfallBox->setWaterFlowEffectiveRate(0.0f);
        mWaterfallBox->setWaterBuoyancyScale(buoyancy);
    }
    if (mWaterfallBoxSub) {
        mWaterfallBoxSub->setWaterFlowEffectiveRate(*mFlowSpeedFactor_m);
        mWaterfallBoxSub->setWaterBuoyancyScale(buoyancy);
    }
}

}  // namespace uking::ai
