#include "Game/Actor/AI/behaviorHorseAttackBehavior.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorse.h"

namespace uking::behavior {

namespace {

// The animation sequences that drive the horse attack.
const sead::SafeString cASNameKickBack = "KickBack";
const sead::SafeString cASNameAttackFront = "AttackFront";

}  // namespace

HorseAttackBehavior::HorseAttackBehavior(const InitArg& arg) : Behavior(arg) {}

HorseAttackBehavior::~HorseAttackBehavior() = default;

bool HorseAttackBehavior::init_(sead::Heap* heap) {
    return true;
}

void HorseAttackBehavior::enter() {
    mAttachPoint = AttachPoint::None;
}

// NON_MATCHING: the logic and the computed values are identical; only the code generation differs.
// clang lays the basic blocks out differently at -O3 (the original shares a single tail block for
// the animation-sequence states and selects the contact layer with conditional branches, while
// this build duplicates the tail and uses a jump table), copies the identity matrices with a
// helper call instead of inline stores, and narrows the ride-state mask to a byte load. This also
// yields a different stack frame.
void HorseAttackBehavior::calc() {
    auto* rideable = mActor->getRideable();
    if (!rideable) {
        mAttachPoint = AttachPoint::None;
        return;
    }

    auto* model = mActor->getModel();
    if (!model) {
        mAttachPoint = AttachPoint::None;
        return;
    }

    auto* body_group = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (!body_group) {
        mAttachPoint = AttachPoint::None;
        return;
    }

    auto* as_list = mActor->getASList();

    AttachPoint new_attach_point = AttachPoint::None;
    f32 power_mult;
    s32 dir_type;

    if (as_list->getCurrentASName(0, 0) == cASNameKickBack) {
        if (as_list->invokeSequenceCallback(3, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                            true)) {
            new_attach_point = AttachPoint::Ankles;
            dir_type = 0;
            power_mult = 1.0f;
        }
    }

    if (new_attach_point == AttachPoint::None &&
        as_list->getCurrentASName(0, 0) == cASNameAttackFront) {
        if (as_list->invokeSequenceCallback(3, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                            true)) {
            new_attach_point = AttachPoint::Head;
            dir_type = -1;
            power_mult = 1.0f;
        }
    }

    if (new_attach_point == AttachPoint::None &&
        as_list->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                        true)) {
        new_attach_point = AttachPoint::RiderAttachBone;
        dir_type = 0;
        power_mult = 0.0f;
    }

    if (new_attach_point == AttachPoint::None) {
        const auto* horse = mActor->getParam()->getRes().mGParamList->getHorse();
        if (horse) {
            const u8 requested = rideable->mASController.mRequestedGear;
            const u8 gear = requested != 0 ? requested : rideable->mASController.mCurrentGear;

            f32 mult = 0.0f;
            if (gear == 4)
                mult = horse->mAttackPowerMultiplierGearTop.ref();
            else if (gear == 3)
                mult = horse->mAttackPowerMultiplierGear3.ref();
            else if (gear == 2)
                mult = horse->mAttackPowerMultiplierGear2.ref();

            if (mult > 0.0f) {
                new_attach_point = AttachPoint::Head;
                dir_type = -1;
                power_mult = mult;
            }
        }

        if (new_attach_point == AttachPoint::None) {
            if (mAttachPoint != AttachPoint::None) {
                mAttachPoint = AttachPoint::None;
                body_group->removeFromWorld();
            }
            return;
        }
    }

    if (mAttachPoint == AttachPoint::None) {
        auto* sensor = uking::act::getActorAttackSensor(mActor);
        const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
        const s32 power = static_cast<s32>(power_mult * static_cast<f32>(attack->mPower.ref()));

        sensor->setAttackParams(0.0f, 0x2000, 0x1004004, power, attack->mImpulse.ref(),
                                attack->mGuardBreakPower.ref(), 1, dir_type, false, 1, -1);

        mHeadKey.search(model, "Head");
        mAnkleLKey.search(model, "Ankle_L");
        mAnkleRKey.search(model, "Ankle_R");
        mRiderAttachBoneKey.search(model, rideable->getProcLink().getRiderAttachBoneName().cstr());
    }

    if (mAttachPoint != new_attach_point) {
        ksys::phys::ContactLayer layer = ksys::phys::ContactLayer::SensorAttackCommon;
        if (new_attach_point != AttachPoint::RiderAttachBone) {
            const u32 ride_state = rideable->getProcLink().mRideState & 0xff;
            if (ride_state == 3 || ride_state == 1)
                layer = ksys::phys::ContactLayer::SensorAttackPlayer;
            else if (ride_state == 2)
                layer = ksys::phys::ContactLayer::SensorAttackEnemy;
        }

        const auto& bodies = body_group->getRigidBodies();
        for (s32 i = 0; i < bodies.size(); ++i) {
            auto* rigid_body = body_group->getRigidBody(i);
            if (rigid_body->getHkBodyName() == mAtkCollisionName) {
                rigid_body->setContactLayer(layer);
                rigid_body->addToWorld();
                break;
            }
        }
    }

    mAttachPoint = new_attach_point;

    switch (mAttachPoint) {
    case AttachPoint::Ankles: {
        const auto& key_l = mAnkleLKey.getKey();
        const auto& key_r = mAnkleRKey.getKey();
        if (!key_l.isValid() || !key_r.isValid())
            return;

        auto* unit_l = model->getUnits()[key_l.model_unit_index]->mModelUnit;
        auto* unit_r = model->getUnits()[key_r.model_unit_index]->mModelUnit;

        sead::Matrix34f mtx_l;
        sead::Matrix34f mtx_r;
        unit_l->getBoneWorldMatrix(&mtx_l, key_l.bone_index);
        unit_r->getBoneWorldMatrix(&mtx_r, key_r.bone_index);

        sead::Matrix34f mtx = sead::Matrix34f::ident;
        mtx.m[0][3] = (mtx_l.m[0][3] + mtx_r.m[0][3]) * 0.5f;
        mtx.m[1][3] = (mtx_l.m[1][3] + mtx_r.m[1][3]) * 0.5f;
        mtx.m[2][3] = (mtx_l.m[2][3] + mtx_r.m[2][3]) * 0.5f;
        body_group->setTransform(mtx);
        break;
    }

    case AttachPoint::RiderAttachBone: {
        const auto& key = mRiderAttachBoneKey.getKey();
        if (!key.isValid())
            return;

        auto* unit = model->getUnits()[key.model_unit_index]->mModelUnit;

        sead::Matrix34f mtx;
        unit->getBoneWorldMatrix(&mtx, key.bone_index);
        mtx = sead::Matrix34f::ident;
        body_group->setTransform(mtx);
        break;
    }

    case AttachPoint::Head: {
        const auto& key = mHeadKey.getKey();
        if (!key.isValid())
            return;

        auto* unit = model->getUnits()[key.model_unit_index]->mModelUnit;

        sead::Matrix34f mtx;
        unit->getBoneWorldMatrix(&mtx, key.bone_index);

        sead::Matrix34f out = sead::Matrix34f::ident;
        out.m[1][3] = mtx.m[1][3] + *mChargeAttackOffsetY_s;
        body_group->setTransform(out);
        break;
    }

    default:
        break;
    }
}

void HorseAttackBehavior::leave() {
    mHeadKey.remove();
    mAnkleLKey.remove();
    mAnkleRKey.remove();
    mRiderAttachBoneKey.remove();

    auto* body_group = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (!body_group)
        return;

    if (*mIsRemovedAllAtkCollision_s) {
        body_group->removeFromWorld();
    } else {
        auto* rigid_body = body_group->findBodyByHavokName(mAtkCollisionName);
        if (rigid_body)
            rigid_body->removeFromWorld();
    }
}

void HorseAttackBehavior::loadParams() {
    getF32(&mChargeAttackOffsetY_s, "ChargeAttackOffsetY");
    getBool(&mIsRemovedAllAtkCollision_s, "IsRemovedAllAtkCollision");
    getString(&mAtkCollisionName, "AtkCollisionName");
}

}  // namespace uking::behavior
