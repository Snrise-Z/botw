#include "Game/Actor/Action/actionBalloonBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {

inline ksys::phys::RigidBody* getTargetBody(ksys::act::Actor* actor) {
    auto* set = actor->getRigidBodyByName(act::getStr_Tgt().cstr());
    if (!set)
        return nullptr;
    if (auto* body = set->findBodyByHavokName("Body"))
        return body;
    return set->getRigidBodies().size() > 0 ? set->getRigidBody(0) : nullptr;
}

}  // namespace

BalloonBase::BalloonBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mBreakTimer(mActor, 0.0f, -1.0f) {}

inline void BalloonBase::deleteRopeActor() {
    if (mRopeActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess rope;
        ksys::act::acquireActor(&mRopeActorLink, &rope);
        rope.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

BalloonBase::~BalloonBase() {
    deleteRopeActor();
}

bool BalloonBase::init_(sead::Heap*) {
    setBaseHeight(mActor->getMtx().getTranslation().y);
    return true;
}

void BalloonBase::setBaseHeight(f32 height) {
    mBaseHeight = height;
}

void BalloonBase::enter_(ksys::act::ai::InlineParamPack*) {
    mUsesRemainsHeightLimit = StageInfo::isMainFieldDungeon();
    if (auto* target = getTargetBody(mActor))
        target->setExcludeFromRayCasts();

    auto* actor = mActor;
    mScaleY = actor->getScale().y;
    mRiseSpeedScale = (mScaleY - 1.0f) * 0.3f + 1.0f;
    mRiseSpeed = *mUpLimitSpeed_s * 30.0f;
    if (auto* body = actor->getMainBody())
        mMass = body->getMass();
    actor->getMtx().getTranslation(mInitialPos);
    mBreakTimer.reset(*mBreakTimer_s);
    if (mIsFlyingBalloon_a)
        *mIsFlyingBalloon_a = true;
}

inline void BalloonBase::releaseHungActor() {
    if (mHungActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess hung;
        if (ksys::act::acquireActor(&mHungActorLink, &hung)) {
            mActor->sendMessageMaybe(*hung.getMessageTransceiverId(), ksys::MessageType(0x080000bd),
                                     nullptr, false);
        }
    }
    mHungActorLink.reset();
    if (mBalloonHungActorBaseProcID_a)
        *mBalloonHungActorBaseProcID_a = -1;
}

// NON_MATCHING: Only the stack slot of the detach MessageType in releaseHungActor differs.
void BalloonBase::leave_() {
    if (auto* target = getTargetBody(mActor))
        target->resetExcludeFromRayCasts();
    deleteRopeActor();
    releaseHungActor();
    if (mIsFlyingBalloon_a)
        *mIsFlyingBalloon_a = false;
}

void BalloonBase::loadParams_() {
    getStaticParam(&mUpLimitSpeed_s, "UpLimitSpeed");
    getStaticParam(&mMaxAccel_s, "MaxAccel");
    getStaticParam(&mMassScale_s, "MassScale");
    getStaticParam(&mHeightLimit_s, "HeightLimit");
    getStaticParam(&mBreakTimer_s, "BreakTimer");
    getStaticParam(&mWindAccScale_s, "WindAccScale");
    getStaticParam(&mWindSpdScale_s, "WindSpdScale");
    getStaticParam(&mStayAccScale_s, "StayAccScale");
    getStaticParam(&mReturnStrengthFactor_s, "ReturnStrengthFactor");
    getStaticParam(&mRemainsHeightLimit_s, "RemainsHeightLimit");
    getStaticParam(&mIsChaseInitHeight_s, "IsChaseInitHeight");
    getStaticParam(&mReturnToOriginalPos_s, "ReturnToOriginalPos");
    getAITreeVariable(&mBalloonHungActorBaseProcID_a, "BalloonHungActorBaseProcID");
    getAITreeVariable(&mIsFlyingBalloon_a, "IsFlyingBalloon");
}

void BalloonBase::calc_() {
    auto* actor = mActor;
    sendMessageToLinkedActor();
    if (!(mBreakTimer.getValue() <= sead::Mathf::epsilon()))
        mBreakTimer.update();

    if (shouldBreak()) {
        deleteRopeActor();
        if (mIsFlyingBalloon_a)
            *mIsFlyingBalloon_a = false;
        if (actor->getDieInfo())
            actor->getDieInfo()->mState = 1;
        actor->deleteAndCreateDropAndEmit(0);
        return;
    }

    auto* body = actor->getMainBody();
    if (!body)
        return;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (!mRopeDetached) {
        const auto detach = [&] {
            mRopeDetached = true;
            mRiseSpeedScale = 1.0f;
            body->setMass(mMass);
            body->resetInertiaAndCenterOfMass();
        };
        if (mRopeActorLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess rope;
            ksys::act::acquireActor(&mRopeActorLink, &rope);
            if (ksys::act::acc::x::isHungPointCutOff(rope))
                detach();
        } else {
            detach();
        }
    }

    if (!mHungActorLink.hasProc()) {
        if (mBalloonHungActorBaseProcID_a && *mBalloonHungActorBaseProcID_a != -1)
            *mBalloonHungActorBaseProcID_a = -1;
    } else if (mRopeDetached) {
        cutOffRope();
    } else {
        ksys::act::ActorLinkConstDataAccess hung;
        if (ksys::act::acquireActor(&mHungActorLink, &hung)) {
            if (hung.checkFlag2(0x1e)) {
                cutOffRope();
            } else if (hung.isWeaponProfile()) {
                ksys::act::ActorLinkConstDataAccess weapon;
                if (ksys::act::acquireActor(&mHungActorLink, &weapon) &&
                    act::Weapon::hasParentActor(weapon))
                    cutOffRope();
            }
        }
    }

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    const f32 max_speed = *mUpLimitSpeed_s * 30.0f * mRiseSpeedScale;
    const f32 speed = actor->getVelocity().y * 30.0f;
    f32 max_accel = mRiseSpeedScale * (*mMaxAccel_s * 30.0f);
    const f32 wind = getWindSpeedY();
    if (*mIsChaseInitHeight_s && !mRopeDetached) {
        if (mBaseHeight - pos.y > 0.0f) {
            sead::Mathf::chase(&mRiseSpeed, max_speed + wind * *mWindSpdScale_s, delta * 0.15f);
            max_accel *= *mStayAccScale_s;
        } else {
            sead::Mathf::chase(&mRiseSpeed, wind * *mWindSpdScale_s, delta * 0.05f);
        }
        const f32 accel =
            sead::Mathf::clampMax(mRiseSpeed - speed, max_accel + wind * *mWindAccScale_s);
        if (accel > 0.0f)
            body->applyLinearImpulse({0.0f, delta * (accel * body->getMass()), 0.0f});
    } else {
        mRiseSpeed = chaseRiseSpeed(mRiseSpeed, max_speed + wind * *mWindSpdScale_s, delta);
        if (speed < mRiseSpeed) {
            // Free rise samples the current core again, but uses the original frame delta.
            ksys::VFR::instance()->getDeltaFrame();
            const f32 accel =
                sead::Mathf::clampMax(mRiseSpeed - speed, max_accel + wind * *mWindAccScale_s);
            body->applyLinearImpulse({0.0f, delta * (body->getMass() * accel), 0.0f});
        }
    }

    if (*mReturnToOriginalPos_s) {
        body->setLinearVelocity({0.0f, body->getLinearVelocity().y, 0.0f});
        sead::Vector3f impulse;
        impulse.setSub(mInitialPos, pos);
        impulse *= *mReturnStrengthFactor_s;
        body->applyLinearImpulse(impulse);
    }
}

sead::Vector3f BalloonBase::getWindSpeed() const {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return sead::Vector3f::zero;
    return chemical->getAccumulatedWindVelocity();
}

f32 BalloonBase::getWindSpeedY() {
    return getWindSpeed().y * mRiseSpeedScale;
}

// NON_MATCHING: Only the stack slot of the rope notification's MessageType temporary differs.
void BalloonBase::sendMessageToLinkedActor() {
    auto* actor = mActor;
    using Flag0 = ksys::map::Object::Flag0;
    bool registered = false;
    if (actor->getAiInhibitor() ||
        (actor->getMapObject() && actor->getMapObject()->getFlags0().isOn(Flag0::IsRegistered)))
        registered = true;
    if (!mRopeActorLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess rope;
    if (ksys::act::acquireActor(&mRopeActorLink, &rope) && !rope.isRegistered() && registered) {
        actor->sendMessageMaybe(*rope.getMessageTransceiverId(), ksys::MessageType(0x03000011),
                                nullptr, true);
    }
}

// NON_MATCHING: Only the stack slot of the detach MessageType in releaseHungActor differs.
void BalloonBase::cutOffRope() {
    if (mRopeActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess rope;
        ksys::act::acquireActor(&mRopeActorLink, &rope);
        ksys::act::acc::x::requestCutOffHungPoint(rope, 1);
    }
    releaseHungActor();
}

f32 BalloonBase::chaseRiseSpeed(f32, f32 target, f32) {
    return target;
}

void BalloonBase::setGravityFactor(f32 factor) {
    if (auto* body = mActor->getMainBody())
        body->setGravityFactor(factor);
}

bool BalloonBase::shouldBreak() {
    if (const auto* life = mActor->getLife(); life && *life <= 0)
        return true;
    if (*mBreakTimer_s > 0.0f && mBreakTimer.getValue() <= sead::Mathf::epsilon())
        return true;
    if (isAboveBreakHeightMaybe())
        return true;
    return false;
}

bool BalloonBase::isAboveBreakHeightMaybe() const {
    const f32 limit = mUsesRemainsHeightLimit ? *mRemainsHeightLimit_s : *mHeightLimit_s;
    return limit > 0.0f && mActor->getMtx().getTranslation().y >= limit;
}

}  // namespace uking::action
