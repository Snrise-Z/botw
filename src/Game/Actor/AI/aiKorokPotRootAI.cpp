#include "Game/Actor/AI/aiKorokPotRootAI.h"

#include <math/seadVector.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

KorokPotRootAI::KorokPotRootAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KorokPotRootAI::~KorokPotRootAI() = default;

bool KorokPotRootAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokPotRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    mActor->getHomeMtx(&mHomeMtx);

    mIsLaunching = true;
    mIsHit = false;
    mLaunchTimer = 0.0f;

    if (*mIsCrayShot_m) {
        mActor->getMainBody()->setMaxImpulse(100.0f);
        mActor->getMainBody()->setGravityFactor(0.3f);
    }
}

// NON_MATCHING: the load of the angular speed parameter pointer and the load of the random number
// generator instance address are scheduled in the opposite order; both are independent loads.
void KorokPotRootAI::calc_() {
    if (*mIsCrayShot_m) {
        if (mIsLaunching) {
            if (mLaunchTimer > 0.0f) {
                mLaunchTimer -= 1.0f;
                if (mLaunchTimer <= 0.0f) {
                    // The timer elapsed: park the pot at its home position until it is launched.
                    mActor->setModelOpacity(1.0f);
                    if (auto* body = mActor->getMainBody()) {
                        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
                        body->changeMotionType(ksys::phys::MotionType::Keyframed);
                        body->setLinearVelocity(sead::Vector3f::zero);
                        body->setTransform(mHomeMtx, ksys::phys::PropagateToLinkedMotions{true});
                    }
                } else {
                    mActor->setModelOpacity(mLaunchTimer * 0.2f);
                }
            }

            if (!mActor->checkBasicSig()) {
                auto* main_body = mActor->getMainBody();
                auto* tgt_body = mActor->getTgtBody();
                if (main_body && tgt_body) {
                    main_body->setLinearVelocity(sead::Vector3f::zero);
                    main_body->setAngularVelocity(sead::Vector3f::zero);
                    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
                    main_body->setContactNone();
                    main_body->resetExcludeFromRayCasts();
                    tgt_body->setContactNone();
                    tgt_body->resetExcludeFromRayCasts();
                    main_body->clearIgnoreImpulses(true);
                    main_body->changeMotionType(ksys::phys::MotionType::Dynamic);

                    // Launch the pot upwards along the home matrix' vertical axis.
                    main_body->applyLinearImpulse(mHomeMtx.getBase(1) * *mCrayLaunchSpeed_m *
                                                  *mCrayLaunchSpeedRate_s);

                    const sead::Vector3f angular_velocity(
                        sead::GlobalRandom::instance()->getF32Range(-*mCrayLaunchAngularSpeed_s,
                                                                    *mCrayLaunchAngularSpeed_s),
                        sead::GlobalRandom::instance()->getF32Range(-*mCrayLaunchAngularSpeed_s,
                                                                    *mCrayLaunchAngularSpeed_s),
                        sead::GlobalRandom::instance()->getF32Range(-*mCrayLaunchAngularSpeed_s,
                                                                    *mCrayLaunchAngularSpeed_s));
                    main_body->setAngularVelocity(angular_velocity);
                }
                mIsLaunching = false;
            }
        } else if (mActor->checkBasicSig()) {
            auto* main_body = mActor->getMainBody();
            auto* tgt_body = mActor->getTgtBody();
            if (main_body && tgt_body) {
                main_body->setContactAll();
                main_body->setExcludeFromRayCasts();
                tgt_body->setContactAll();
                tgt_body->setExcludeFromRayCasts();
                main_body->clearIgnoreImpulses(false);
                mLaunchTimer = 5.0f;
            }
            mIsLaunching = true;
        } else {
            auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
            if (damage_mgr) {
                const s32 damage_type = damage_mgr->getDamageType();
                const s32 reaction_type = damage_mgr->getReactionType();
                if (static_cast<u32>(reaction_type) <= 4) {
                    if ((damage_type | 1) == 0x1f)
                        mActor->emitBasicSigOn();
                    else
                        mIsHit = true;
                } else if ((damage_type | 1) == 0x1f && reaction_type == 6) {
                    mActor->emitBasicSigOn();
                }
            }
        }
    } else {
        auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
        if (damage_mgr) {
            const s32 damage_type = damage_mgr->getDamageType();
            [[maybe_unused]] const s32 reaction_type = damage_mgr->getReactionType();
            if ((damage_type | 1) == 0x1f)
                mActor->emitBasicSigOn();
        }
    }
}

void KorokPotRootAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokPotRootAI::loadParams_() {
    getStaticParam(&mCrayLaunchSpeedRate_s, "CrayLaunchSpeedRate");
    getStaticParam(&mCrayLaunchAngularSpeed_s, "CrayLaunchAngularSpeed");
    getMapUnitParam(&mCrayLaunchSpeed_m, "CrayLaunchSpeed");
    getMapUnitParam(&mIsCrayShot_m, "IsCrayShot");
}

}  // namespace uking::ai
