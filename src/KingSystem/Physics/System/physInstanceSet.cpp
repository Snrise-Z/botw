#include "KingSystem/Physics/System/physInstanceSet.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Rig/physModelBoneAccessor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactInfoParam.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physGroupFilter.h"
#include "KingSystem/Physics/System/physParamSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceRagdollBlendWeight.h"
#include "KingSystem/Utils/Debug.h"

namespace ksys::phys {

// NON_MATCHING: in the SystemGroupHandler setup the compiler keeps each handler pointer live in a
// register across the actor-name/profile calls instead of reloading it from mSystemGroupHandlers,
// so a few loads differ in register and position; the rest of the constructor is identical (788).
InstanceSet::InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                         const ParamSet& param_set)
    : mName(actor_name), mParamSet(&param_set) {
    mFlags.change(Flag::MapConstActive, actor_profile == "MapConstActive");
    mFlags.change(Flag::MapConstPassive, actor_profile == "MapConstPassive");
    mFlags.change(Flag::MapConst, mFlags.isAnyOn({Flag::MapConstPassive, Flag::MapConstActive}));
    mFlags.change(Flag::ViewerConstPassive, actor_name.findIndex("Viewer_ConstPassive") != -1);

    bool create_handlers = false;
    if (*mParamSet->use_system_group_handler) {
        if (*mParamSet->use_rigid_body_set_num > 0 || *mParamSet->use_character_controller)
            create_handlers = mFlags.isOff(Flag::MapConst);
        else
            create_handlers = mFlags.isOff(Flag::MapConst) && *mParamSet->use_ragdoll;
    }

    if (create_handlers) {
        mSystemGroupHandlers[0] =
            System::instance()->addSystemGroupHandler(ContactLayerType::Entity);
        mSystemGroupHandlers[1] =
            System::instance()->addSystemGroupHandler(ContactLayerType::Sensor);
        for (auto* handler : mSystemGroupHandlers)
            handler->setActorName(actor_name.cstr());
        for (auto* handler : mSystemGroupHandlers)
            handler->setActorProfile(actor_profile.cstr());
    } else {
        mSystemGroupHandlers[0] = nullptr;
        mSystemGroupHandlers[1] = nullptr;
    }

    mAssignedSystemGroupHandlers[0] = mSystemGroupHandlers[0];
    mAssignedSystemGroupHandlers[1] = mSystemGroupHandlers[1];
}

InstanceSet::~InstanceSet() {
    util::PrintDebug("~InstanceSet");
}

void InstanceSet::setMtxDirty() {
    mFlags.set(Flag::MtxDirty);
    if (mClothSet != nullptr) {
        mFlags.set(Flag::MtxDirty);
        mFlags.set(Flag::DisableDraw);
    }
}

void InstanceSet::disableDrawIfClothSet() {
    if (mClothSet != nullptr) {
        mFlags.set(Flag::DisableDraw);
    }
}

void InstanceSet::setInDemo() {
    mFlags.set(Flag::InDemo);
}

void InstanceSet::resetInDemo() {
    mFlags.reset(Flag::InDemo);
}

void InstanceSet::setClothVisibilitySetting(s32 setting) {
    if (mFlags.isOn(Flag::InDemo))
        return;

    switch (setting) {
    case -2:
        mFlags.reset(Flag::Cloth2);
        mFlags.set(Flag::Cloth1);
        break;
    case -1:
        mFlags.reset(Flag::Cloth3);
        mFlags.reset(Flag::Cloth2);
        mFlags.reset(Flag::Cloth1);
        mFlags.set(Flag::Cloth2);
        mFlags.set(Flag::Cloth3);
        break;
    case 0:
        mFlags.reset(Flag::Cloth1);
        mFlags.reset(Flag::Cloth2);
        mFlags.set(Flag::Cloth3);
        break;
    case 1:
        mFlags.reset(Flag::Cloth1);
        mFlags.reset(Flag::Cloth2);
        mFlags.reset(Flag::Cloth3);
        break;
    }
}

void InstanceSet::copyClothVisibilitySetting(InstanceSet* other) {
    if (other == nullptr)
        return;

    s32 setting = other->getClothVisibilitySetting();
    setClothVisibilitySetting(setting);
}

s32 InstanceSet::getClothVisibilitySetting() const {
    s32 setting;
    if (mFlags.isOn(Flag::Cloth1)) {
        setting = -2;
    } else if (mFlags.isOn(Flag::Cloth2)) {
        setting = -1;
    } else if (mFlags.isOn(Flag::Cloth3)) {
        setting = 0;
    } else {
        setting = 1;
    }
    return setting;
}

void InstanceSet::addToWorld() {
    for (auto& rb : mRigidBodySets) {
        rb.addToWorld();
    }

    for (auto& body : mList) {
        body->addToWorld();
    }

    if (mCharacterController != nullptr)
        mCharacterController->addToWorld();
}

void InstanceSet::enableContactLayer(phys::ContactLayer layer) {
    bool sensor = phys::getContactLayerType(layer) != ContactLayerType::Entity;

    for (auto& rb : mRigidBodySets) {
        rb.enableContactLayer(layer);
    }
    if (sensor)
        return;

    if (mRagdollInstance != nullptr)
        mRagdollInstance->enableContactLayer(layer);

    if (mCharacterController != nullptr)
        mCharacterController->enableContactLayer(layer);
}

void InstanceSet::disableContactLayer(phys::ContactLayer layer) {
    bool sensor = phys::getContactLayerType(layer) != ContactLayerType::Entity;

    for (auto& rb : mRigidBodySets) {
        rb.disableContactLayer(layer);
    }
    if (sensor)
        return;

    if (mRagdollInstance != nullptr)
        mRagdollInstance->disableContactLayer(layer);

    if (mCharacterController != nullptr)
        mCharacterController->disableContactLayer(layer);
}

void InstanceSet::disableAllContactLayers() {
    for (auto& rb : mRigidBodySets) {
        rb.disableAllContactLayers();
    }
    if (mRagdollInstance != nullptr) {
        mRagdollInstance->setContactNone();
    }
    if (mCharacterController != nullptr) {
        mCharacterController->setContactNone();
    }
}

RigidBody* InstanceSet::getRigidBody(s32 body_group_idx, s32 body_idx) const {
    if (mRigidBodySets.size() <= body_group_idx)
        return nullptr;
    return mRigidBodySets[body_group_idx]->getRigidBody(body_idx);
}

void InstanceSet::applyRigidBodyParam(phys::RigidBody* body, phys::RigidBodyParam* param) {
    if (body == nullptr)
        return;

    phys::RigidBodyInstanceParam instance_params;
    param->makeInstanceParam(&instance_params);
    if (instance_params.contact_layer == phys::ContactLayer::SensorCustomReceiver) {
        body->setSensorCustomReceiver(instance_params.receiver_mask,
                                      mAssignedSystemGroupHandlers[body->isSensor()]);
    } else if (instance_params.groundhit_mask) {
        body->setGroundHitMask(instance_params.contact_layer, instance_params.groundhit_mask);
    } else {
        body->setContactLayerAndGroundHitAndHandler(instance_params.contact_layer,
                                                    instance_params.groundhit,
                                                    mAssignedSystemGroupHandlers[body->isSensor()]);
    }
    body->enableGroundCollision(instance_params.no_hit_ground == 0);
    body->enableWaterCollision(instance_params.no_hit_water == 0);
    body->clearSensorReceiverIgnoredLayer();
}

RigidBody* InstanceSet::findRigidBody(const sead::SafeString& name) const {
    for (auto& rb : mRigidBodySets) {
        RigidBody* p = rb.findBodyByHavokName(name);
        if (p != nullptr)
            return p;
    }
    return nullptr;
}

// NON_MATCHING: the compiler keeps one more callee-saved value live across the function, so the
// frame is 16 bytes larger; it also emits an unordered branch for the scale-validity test where the
// original emits an ordered one (the unordered case is unreachable because NaN was already
// rejected). The logic is identical to the original.
void InstanceSet::setMtxAndScale(const sead::Matrix34f& mtx, bool remove_from_world,
                                 bool reset_velocities, f32 scale) {
    const bool scale_unchanged = sead::Mathf::equalsEpsilon(mScale, scale);

    bool added = false;
    if (mRagdollInstance != nullptr)
        added = mRagdollInstance->getWorldState() == RagdollInstance::WorldState::AddedToWorld;

    if (mModel != nullptr &&
        (mSupportBoneWork != nullptr || added || mLinkMatrices.size() > 0 || mClothSet != nullptr))
        mModel->setMtx(mtx);

    if ((mSupportBoneWork != nullptr || added) && mModelBoneAccessor != nullptr)
        mModelBoneAccessor->copyModelPoseToHavok(added ? ModelBoneAccessor::EnableScale::No :
                                                         ModelBoneAccessor::EnableScale::Yes);

    for (auto& set : mRigidBodySets) {
        if (remove_from_world)
            set.removeFromWorld();
        set.setTransform(mtx);
        if (!scale_unchanged)
            set.setScale(scale);
    }

    setMtxForLinkMatrices(mtx, remove_from_world, reset_velocities, false);

    if (mRagdollInstance != nullptr) {
        if (remove_from_world)
            mRagdollInstance->removeFromWorld();
        mRagdollInstance->setTransform(mtx);
        if (!scale_unchanged)
            mRagdollInstance->setScale(scale / mScale);
    }

    if (mCharacterController != nullptr) {
        mCharacterController->setMtxForWarp(mtx);
        if (!scale_unchanged)
            mCharacterController->setScale(scale);
    }

    if (mNavMeshCharacter != nullptr) {
        mNavMeshCharacter->setPosition(sead::Vector3f(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]));
        mNavMeshCharacter->setSearchDirection(
            sead::Vector3f(mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]));
        if (!scale_unchanged && !sead::Mathf::isNan(scale) &&
            sead::Mathf::abs(scale) <= sead::Mathf::maxNumber() &&
            mNavMeshCharacter->getSearchRadiusScale() != scale) {
            mNavMeshCharacter->setSearchRadiusScale(scale);
        }
    }

    if (mClothSet != nullptr)
        mFlags.set(Flag::DisableDraw);
    mScale = scale;
    mFlags.reset(Flag::MtxDirty);
    mFlags.set(Flag::MtxApplied);
}

// NON_MATCHING: the original loop body reloads the link matrix pointer after the potentially
// aliasing RigidBody::removeFromWorld() call, whereas the compiler here keeps the already loaded
// element pointer in a register across the call; two redundant loads are dropped (8 bytes).
void InstanceSet::setMtxForLinkMatrices(const sead::Matrix34f& mtx, bool remove_from_world,
                                        bool reset_velocities, bool update_model_mtx) {
    if (mModel != nullptr && update_model_mtx)
        mModel->setMtx(mtx);

    for (auto& matrix : mLinkMatrices) {
        RigidBody* body = matrix.mRigidBody;

        if (remove_from_world)
            body->removeFromWorld();

        if (matrix.mSkipTransform)
            continue;
        if (!matrix.mAlwaysSetTransform && body->getMotionType() != MotionType::Keyframed)
            continue;

        if (matrix.mModelUnitIndex == -1 || matrix.mBoneIndex == -1) {
            body->setTransform(mtx, PropagateToLinkedMotions{true});
        } else {
            auto* unit = mModel->getUnits()[matrix.mModelUnitIndex]->mModelUnit;
            sead::Matrix34f bone_mtx;
            unit->getBoneWorldMatrix(&bone_mtx, matrix.mBoneIndex);
            body->setTransform(bone_mtx, PropagateToLinkedMotions{true});
        }

        if (reset_velocities) {
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }
    }
}

// NON_MATCHING: the bounds-checked array access used for the return value normally emits a
// redundant negative-index guard; here the compiler proves the loop counter non-negative and
// drops it, so the function is one instruction (4 bytes) shorter than the original.
RigidBodySet* InstanceSet::findBodyGroupByName(const sead::SafeString& name) const {
    s32 idx = 0;
    for (auto& set : mRigidBodySets) {
        if (mRigidBodySets[idx] != nullptr && name == set.getName())
            return mRigidBodySets[idx];
        ++idx;
    }
    return nullptr;
}

// NON_MATCHING: same as the const overload above: one instruction (4 bytes) shorter because the
// compiler proves the loop counter non-negative and drops the redundant negative-index guard.
RigidBodySet* InstanceSet::findBodyGroupByName(const sead::SafeString& name) {
    s32 idx = 0;
    for (auto& set : mRigidBodySets) {
        if (mRigidBodySets[idx] != nullptr && name == set.getName())
            return mRigidBodySets[idx];
        ++idx;
    }
    return nullptr;
}

s32 InstanceSet::findContactPointInfo(const sead::SafeString& name) const {
    s32 idx = 0;
    for (auto& info : mContactPointInfo) {
        if (name == info.getName())
            return idx;
        idx++;
    }
    return -1;
}

s32 InstanceSet::findCollisionInfo(const sead::SafeString& name) const {
    s32 idx = 0;
    for (auto& info : mCollisionInfo) {
        if (name == info.getName())
            return idx;
        idx++;
    }
    return -1;
}

void InstanceSet::updateMtx(const sead::Matrix34f& mtx) {
    if (mFlags.isOff(Flag::Active))
        return;

    if (mFlags.isOn(Flag::ResetTransform)) {
        setLinkMatrixTransforms(mtx, true, false);
    } else {
        mFlags.reset(Flag::MtxApplied);
        if (mFlags.isOn(Flag::MtxDirty))
            setMtxAndScale(mtx, false, false, mScale);
    }
    mFlags.reset(Flag::ResetTransform);

    if (mRagdollInstance == nullptr)
        return;

    if (mRagdollInstance->getWorldState() == RagdollInstance::WorldState::AddedToWorld)
        setLinkMatrixTransforms(mtx, false, false);
}

s32 InstanceSet::findRagdollBlendWeightStateIdx(const sead::SafeString& name) const {
    if (mRagdollBlendWt == nullptr)
        return -1;

    s32 idx = mRagdollBlendWt->findStateIdx(name);
    if (idx >= 0)
        return idx + 2;

    if (name == "full_dynamic") {
        return 1;
    }
    if (name == "full_key_framed") {
        return 0;
    }

    return -1;
}

bool InstanceSet::initContactInfo(sead::Heap* heap) {
    ContactInfoParam* contact_info = mParamSet->contact_info;
    if (contact_info == nullptr)
        return false;

    ContactMgr* contact_mgr = System::instance()->getContactMgr();

    s32 contact_point_info_num = *contact_info->contact_point_info_num;
    if (contact_point_info_num > 0) {
        mContactPointInfo.allocBuffer(contact_point_info_num, heap, 8);
        for (s32 i = 0; i < contact_point_info_num; ++i) {
            auto& entry = contact_info->contact_point_info[i];
            s32 num = *entry.num;
            sead::SafeString name(*entry.name);
            sead::SafeString type(*entry.type);
            ContactPointInfo* info = ContactPointInfo::make(heap, num, name, 0, 0, 0);
            contact_mgr->initLayerMasks(info, type);
            // The actor name is shared with Havok, so make sure it is null-terminated.
            mName.cstr();
            mContactPointInfo.pushBack(info);
        }
    }

    s32 collision_info_num = *contact_info->collision_info_num;
    if (collision_info_num > 0) {
        mCollisionInfo.allocBuffer(collision_info_num, heap, 8);
        for (s32 i = 0; i < collision_info_num; ++i) {
            auto& entry = contact_info->collision_info[i];
            sead::SafeString name(*entry.name);
            sead::SafeString type(*entry.type);
            CollisionInfo* info = CollisionInfo::make(heap, name);
            contact_mgr->initLayerMasks(info, type);
            // The actor name is shared with Havok, so make sure it is null-terminated.
            mName.cstr();
            mCollisionInfo.pushBack(info);
        }
    }

    return true;
}

}  // namespace ksys::phys
