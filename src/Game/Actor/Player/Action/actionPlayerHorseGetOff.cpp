#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::action {

PlayerHorseGetOff::PlayerHorseGetOff(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHorseGetOff::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x200000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags |= 0x2;

    static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DismountHorse", true,
                                                                        -1.0f);

    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::Hover);

    mFrameCounter = 0;
    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted = true;
    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(30.0f);
}

void PlayerHorseGetOff::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::InAir);
}

void PlayerHorseGetOff::loadParams_() {
    getStaticParam(&mSideFallSpeed_s, "SideFallSpeed");
}

// NON_MATCHING: pure codegen. The compiler keeps the player pointer in different registers, uses a
// smaller stack frame, fuses some multiply-add pairs into fused multiply-adds and inlines the
// animation matrix copy, so the spill slots and the block ordering differ. The operations, their
// operand order and the stored values are the same.
void PlayerHorseGetOff::calc_() {
    if (++mFrameCounter == 2) {
        const sead::Vector3f& move = mActor->getASList()->getAnimDrivenMoveVec();
        if (sead::Mathf::abs(move.length()) > 0.01f)
            static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x800000;
        else
            static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400000;
    }

    if (static_cast<uking::act::Player*>(mActor)->mRideInfo.mRideState & 1) {
        auto* as_list = mActor->getASList();
        if (as_list->invokeSequenceCallback(0x26, nullptr, 0, 0, &ksys::as::isEntryState, 0,
                                            true) &&
            as_list->invokeSequenceCallback(0x27, nullptr, 0, 0, &ksys::as::isEntryState, 0,
                                            true)) {
            static_cast<uking::act::Player*>(mActor)->mRideInfo.unride();

            const f32 frame = as_list->getSequenceValue(0, 0, &ksys::as::getSlotFrame, 0);

            sead::Matrix34f anim_mtx;
            as_list->getAnimDrivenMtx(&anim_mtx, false, 0.0f);
            sead::Matrix34f anim_mtx_next;
            as_list->getAnimDrivenMtx(&anim_mtx_next, false, frame + 1.0f);

            sead::Vector3f delta = anim_mtx_next.getTranslation() - anim_mtx.getTranslation();

            sead::Vector3f facing(static_cast<uking::act::Player*>(mActor)->mBasis(0, 2),
                                  static_cast<uking::act::Player*>(mActor)->mBasis(1, 2),
                                  static_cast<uking::act::Player*>(mActor)->mBasis(2, 2));
            facing.normalize();
            sead::rotateY(&delta, sead::Mathf::atan2(facing.x, facing.z));

            if (auto* cc = mActor->getCharacterController()) {
                cc->addToWorld();

                sead::Vector3f target =
                    static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos + delta +
                    mActor->getVelocity() * 2.0f;
                bool hit = false;
                {
                    f32 radius = 0.35f;
                    cc->getFormRadius(&radius, 0);
                    radius *= 0.7f;

                    ksys::phys::SphereCast cast(
                        ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player,
                        mActor->getPhysics()->getAssignedSystemGroupHandler(0), 0x80,
                        ksys::phys::ShapeCast::Mode::StopAtFirstHit,
                        sead::Vector3f(0.0f, radius, 0.0f), radius, sead::SafeString::cEmptyString,
                        ksys::phys::LowPriority::No);

                    if (auto* info = cast.getContactPointInfo()) {
                        ksys::phys::LayerMaskBuilder mask_builder;
                        mask_builder.addLayer(ksys::phys::ContactLayer::EntityGround);
                        mask_builder.addLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
                        mask_builder.addLayer(ksys::phys::ContactLayer::EntityGroundObject);
                        mask_builder.addLayer(ksys::phys::ContactLayer::EntityTree);
                        mask_builder.addLayer(ksys::phys::ContactLayer::EntityAirWall);
                        info->setLayerMasks(mask_builder);

                        sead::Vector3f start =
                            static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos -
                            sead::Vector3f(static_cast<uking::act::Player*>(mActor)->mBasis(0, 1),
                                           static_cast<uking::act::Player*>(mActor)->mBasis(1, 1),
                                           static_cast<uking::act::Player*>(mActor)->mBasis(2, 1)) *
                                0.2f;
                        sead::Vector3f dir = target - start;
                        dir.normalize();
                        start += dir * radius * 0.8f;
                        cast.setStartAndEnd(start, target);

                        // Called through the base reference so that the cast goes through
                        // ShapeCast::executeQuery.
                        ksys::phys::ShapeCast& shape_cast = cast;
                        if (shape_cast.executeQuery(
                                ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                            target = info->begin().getHitPosition(cast);
                            hit = true;

                            ksys::phys::RayCastBodyQuery query(
                                mActor->getPhysics()->getAssignedSystemGroupHandler(0),
                                ksys::phys::GroundHit::Player);
                            query.setLayers(mask_builder);
                            query.setStartAndDisplacement(target, sead::Vector3f::ey * 1.8f);
                            query.worldRayCast(ksys::phys::ContactLayerType::Entity);
                            if (query.hasHit()) {
                                sead::Vector3f ray_start =
                                    static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
                                sead::Vector3f ray_end =
                                    static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
                                ray_end.y -= 1.8f;
                                query.setStartAndEnd(ray_start, ray_end);
                                query.worldRayCast(ksys::phys::ContactLayerType::Entity);
                                if (query.hasHit())
                                    query.getHitPosition(&target);
                                else
                                    target = ray_end;
                            }
                        }
                    }
                }

                warpActorToPosition(cc, target);
                if (auto* ragdoll = static_cast<uking::act::Player*>(mActor)->getRagdollPhysics())
                    setPlayerRagdollHorseGetOffPosMaybe(ragdoll, true, target);

                anim_mtx.invert();
                sead::Matrix34f anim_delta;
                anim_delta.setMul(anim_mtx_next, anim_mtx);
                sead::Matrix34f basis = static_cast<uking::act::Player*>(mActor)->mBasis;
                sead::Matrix34f prod;
                prod.setMul(anim_delta, basis);
                sead::Vector3f up = prod.getBase(1);
                up.normalize();
                sead::Quatf rot;
                rot.makeVectorRotation(up, sead::Vector3f::ey);
                sead::Matrix34f rot_mtx;
                rot_mtx.fromQuat(rot);
                sead::Matrix34f new_basis;
                new_basis.setMul(rot_mtx, prod);
                new_basis.setTranslation(
                    static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos);
                static_cast<uking::act::Player*>(mActor)->mBasis = new_basis;
                cc->setMtxForRotation(new_basis);

                if (static_cast<uking::act::Player*>(mActor)->mStateFlags & 0x400000) {
                    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(31);
                    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(30);
                    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe(
                        "Fall", true, -1.0f);

                    sead::Vector3f velocity(0.0f, -(*mSideFallSpeed_s), 0.0f);
                    if (hit)
                        velocity = sead::Vector3f::zero;
                    cc->setVelocity(velocity);

                    if (!mActor->getAiInhibitor() &&
                        !(mActor->getMapObject() && mActor->getMapObject()->getFlags0().isOn(
                                                        ksys::map::Object::Flag0::IsRegistered)))
                        setFinished();
                }
            }
        }
    } else {
        if (!(static_cast<uking::act::Player*>(mActor)->mStateFlags & 0x400000))
            static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToCharController(
                sead::Vector3f::zero);
        else
            static_cast<uking::act::Player*>(mActor)->actionCommon();
    }

    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
        if (mActor->getASList()->getCurrentASName(0, 0) == "Fall") {
            if (static_cast<uking::act::Player*>(mActor)->isSurfingOnGround())
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Land", true,
                                                                                    -1.0f);
        } else if (mActor->getASList()->getCurrentASName(0, 0) == "Land") {
            if (mActor->getASList()->isASFinished(0, 0)) {
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait",
                                                                                    true, -1.0f);
                setFinished();
            }
        }

        if (!(static_cast<uking::act::Player*>(mActor)->mActionTimer.value <=
              sead::Mathf::epsilon()))
            static_cast<uking::act::Player*>(mActor)->mActionTimer.update();
        else
            setFinished();
    } else {
        if (mActor->getASList()->isASFinished(0, 0))
            setFinished();
    }
}

bool PlayerHorseGetOff::isChangeable() const {
    return false;
}

}  // namespace uking::action
