#include "Game/Actor/MagneComponent.h"

#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking {

namespace {

bool isHandleValid(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

bool isHandleValid(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// The SLink event parameters that follow the xlink2::Event base. xlink2::EventSLink declares
/// them private, so model the ones used to control the sound's volume and pitch here.
struct SLinkEventParams {
    /* 0x00 */ u16 bitFlag1;
    /* 0x02 */ u16 bitFlag2;
    /* 0x04 */ f32 volumeScale;
    /* 0x08 */ f32 volumeTvScale;
    /* 0x0c */ f32 pitchScale;
};

SLinkEventParams* getSLinkEventParams(xlink2::Event* event) {
    return reinterpret_cast<SLinkEventParams*>(reinterpret_cast<u8*>(event) +
                                               sizeof(xlink2::Event));
}

/// Sets the sound's volume scale and marks it as explicitly set.
void setSLinkVolume(xlink2::HandleSLink& handle, f32 volume) {
    auto* params = getSLinkEventParams(handle.getEvent());
    params->bitFlag1 |= 1;
    params->volumeScale = volume;
    params->bitFlag2 |= 1;
}

/// Sets the sound's pitch scale and marks it as explicitly set.
void setSLinkPitch(xlink2::HandleSLink& handle, f32 pitch) {
    auto* params = getSLinkEventParams(handle.getEvent());
    params->bitFlag1 |= 1 << 2;
    params->pitchScale = pitch;
    params->bitFlag2 |= 1 << 2;
}

xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

/// The line marker's two extra delay emit parameters that the library does not model.
struct LineMarkerExtraParam {
    /* 0x00 */ f32 blend;
    /* 0x04 */ f32 length;
};

LineMarkerExtraParam* getLineMarkerExtraParam(xlink2::EventELink::DelayEmitParam* param) {
    return reinterpret_cast<LineMarkerExtraParam*>(reinterpret_cast<u8*>(param) + 0x74);
}

/// Kills the ELink event held by @a handle, logging the asset key name.
void killELink(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::kill(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::kill(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->kill();
}

/// Points the marker effect held by @a handle at @a pos and gives it a unit scale.
void setMarkerParam(xlink2::HandleELink& handle, const sead::Vector3f& pos) {
    auto* param = getDelayEmitParam(handle.getEvent());
    param->position = pos;
    param->scale.set(1.0f, 1.0f, 1.0f);
    param->flag1.setBit(2);
}

/// Sets the line marker's blend flag and its length.
void setLineMarkerLength(xlink2::HandleELink& handle, f32 length) {
    auto* param = getDelayEmitParam(handle.getEvent());
    auto* extra = getLineMarkerExtraParam(param);
    extra->blend = 1.0f;
    param->flag1.setBit(10);
    extra->length = length;
}

}  // namespace

MagneComponent::MagneComponent() {
    mFlags.setBitOn(0);
}

MagneComponent::~MagneComponent() {
    cancelMagneGrabIfTarget();
}

void MagneComponent::cancelMagneGrabIfTarget() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    if (mgr->mGrabbedComponent.load() == this) {
        endMagneGrab(&mgr->mGrabState, 0);
    } else if (mgr->mMagneTargetActorLink.hasProcById(mActor)) {
        mgr->requestCancelMagneGrab();
    }
}

bool MagneComponent::isMagneGrabbed() const {
    if (!mFlags.isBitOn(2))
        return false;
    auto* mgr = MagneMgr::instance();
    return mgr && mgr->isMagneGrabbing();
}

// NON_MATCHING: the compiler keeps `this` in a callee-saved register next to the flag
// address and places one flag reload and the skip branch slightly differently.
void MagneComponent::setMagneEnabled(bool enabled) {
    if (mFlags.isBitOn(0)) {
        if (!enabled && mFlags.isBitOn(1)) {
            mActor->resetStasisFlags(3);
            mFlags.setBitOff(7);
        }
    }

    if (!mFlags.isBitOn(0) && enabled && mFlags.isBitOn(1))
        mActor->setStasisFlags(1);

    if (enabled)
        mFlags.setBitOn(0);
    else
        mFlags.setBitOff(0);
}

bool MagneComponent::isMagneEnabled() const {
    return mFlags.isBitOn(0);
}

bool MagneComponent::isMagneGrabBlockedByContact() const {
    if (mFlags.isBitOn(8))
        return true;
    return mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget);
}

// NON_MATCHING: the flag bit is cleared before the rigid body loop instead of on the
// "no metal body" exit paths, so the atomic flag update sits in a slightly different place.
void MagneComponent::init(ksys::act::Actor* actor) {
    mActor = actor;
    mFlags.setBitOff(1);

    if (actor) {
        if (auto* bodies = actor->getRigidBodyByName(uking::act::getStr_Tgt().cstr())) {
            const auto& rigid_bodies = bodies->getRigidBodies();
            const s32 num_bodies = rigid_bodies.size();
            for (s32 i = 0; i < num_bodies; ++i) {
                if (isMetalRigidBody(rigid_bodies[i])) {
                    mFlags.setBitOn(1);
                    break;
                }
            }
        }
    }

    if (mFlags.isBitOn(1)) {
        mActor->setStasisFlags(1);
        updateTerrorRadiusFromActorBoundsMaybe();
    }

    mFlags.setBitOff(3);
}

void MagneComponent::requestCancelMagneGrab() {
    if (!isMagneGrabbed())
        return;

    MagneMgr::instance()->requestCancelMagneGrab();

    if (auto* body = mActor->getMainBody())
        body->setMotionFlag(ksys::phys::RigidBody::MotionFlag::ActivateRequested);
}

void MagneComponent::cancelMagneGrabIfTarget_0() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    if (mgr->mGrabbedComponent.load() == this)
        endMagneGrab(&mgr->mGrabState, 0);
    else if (mgr->mMagneTargetActorLink.hasProcById(mActor))
        mgr->requestCancelMagneGrab();
}

void MagneComponent::cancelMagneGrabIfTarget_1() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    if (mgr->mGrabbedComponent.load() == this)
        endMagneGrab(&mgr->mGrabState, 0);
    else if (mgr->mMagneTargetActorLink.hasProcById(mActor))
        mgr->requestCancelMagneGrab();
}

void MagneComponent::startMagneGrab() {
    setUpGrabbedTarget();
}

// NON_MATCHING: only register and stack slot allocation differ; the line length for the
// missing-ground case is emitted as the constant it evaluates to instead of being re-derived
// from the ray displacement.
void MagneComponent::updateMagneMarkerEffects(MagneMgr::GrabState* grab_state) {
    sead::Vector3f start;
    mActor->getWorldPos(&start);
    const sead::Vector3f displacement = sead::Vector3f::ey * -20.0f;

    ksys::phys::RayCastBodyQuery query(
        act::getActorPhysicsSystemGroupHandler(mActor, ksys::phys::ContactLayerType::Entity),
        ksys::phys::GroundHit::HitAll);
    act::enableRayCastGroundObjectAndCharacterLayers(query);
    query.setStartAndDisplacement(start, displacement);

    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        // Nothing below the actor: draw the line marker from the actor downwards.
        auto& line2 = grab_state->mMagneMarkerLine2;
        if (!isHandleValid(line2))
            line2 = ksys::eft::searchAndEmitELink(
                ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneMarkerLine_2");
        if (isHandleValid(line2)) {
            setMarkerParam(line2, start);
            if (isHandleValid(line2))
                setLineMarkerLength(line2, 20.0f);
        }

        killELink(grab_state->mMagneMarkerGround);
        killELink(grab_state->mMagneMarkerLine1);
    } else {
        sead::Vector3f hit;
        query.getHitPosition(&hit);

        auto& ground = grab_state->mMagneMarkerGround;
        if (!isHandleValid(ground))
            ground = ksys::eft::searchAndEmitELink(
                ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneMarkerGround");
        if (isHandleValid(ground))
            setMarkerParam(ground, hit);

        auto& line1 = grab_state->mMagneMarkerLine1;
        if (!isHandleValid(line1))
            line1 = ksys::eft::searchAndEmitELink(
                ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneMarkerLine_1");
        if (isHandleValid(line1)) {
            setMarkerParam(line1, start);
            if (isHandleValid(line1))
                setLineMarkerLength(line1, start.y - hit.y);
        }

        killELink(grab_state->mMagneMarkerLine2);
    }
}

// NON_MATCHING: only register allocation differs; for the two max() calls the compiler picks a
// NaN-ignoring maximum where the original uses a NaN-propagating one.
void MagneComponent::updateMagneCatchSounds(MagneMgr::GrabState* grab_state) {
    // Emit the catch sound when there is none yet, and mark that the catch has been played.
    if (!isHandleValid(grab_state->mMagneCatchSound)) {
        const auto hit_proc = ksys::reaction::ReactionMgr::instance()->getHitProc();
        grab_state->mMagneCatchSound =
            ksys::snd::searchAndEmitSLink(hit_proc, "MagneCatchMoving", false);

        if (!mFlags.isBitOn(3)) {
            auto handle = ksys::snd::searchAndEmitSLink(hit_proc, "MagneCatchCatch", false);
            if (isHandleValid(handle))
                static_cast<xlink2::EventSLink*>(handle.getEvent())
                    ->setPos(mActor->getMtx().getTranslation());
            mFlags.setBitOn(3);
        }
    }

    // Modulate the catch sound's volume and pitch by the change of the actor's speed since the
    // grab started.
    if (isHandleValid(grab_state->mMagneCatchSound)) {
        auto* event = static_cast<xlink2::EventSLink*>(grab_state->mMagneCatchSound.getEvent());
        event->setPos(mActor->getMtx().getTranslation());

        const f32 speed = mActor->getVelocity().length();
        const f32 initial_speed = grab_state->mVelocityAtGrab.length();
        const f32 speed_diff = speed - initial_speed;
        const f32 ratio = sead::Mathf::clamp2(-0.2f, speed_diff, 0.2f) / 0.2f;

        f32 volume;
        f32 pitch;
        if (speed_diff >= 0.0f) {
            volume = ratio * 0.4f + 0.6f;
            pitch = ratio;
        } else {
            volume = 0.6f;
            pitch = ratio * 0.25f;
        }

        if (isHandleValid(grab_state->mMagneCatchSound))
            setSLinkVolume(grab_state->mMagneCatchSound, sead::Mathf::max(volume, 0.0f));
        if (isHandleValid(grab_state->mMagneCatchSound))
            setSLinkPitch(grab_state->mMagneCatchSound, sead::Mathf::max(pitch + 1.0f, 0.0f));
    }

    // Play the fast catch sound when the actor is moving quickly enough, with a short cooldown.
    if (mActor->getVelocity().length() >= 0.4f) {
        if (grab_state->mCatchFastCooldown < 1) {
            auto handle = ksys::snd::searchAndEmitSLink(
                ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneCatchFast", false);
            if (isHandleValid(handle))
                static_cast<xlink2::EventSLink*>(handle.getEvent())
                    ->setPos(mActor->getMtx().getTranslation());
        }
        grab_state->mCatchFastCooldown = 8;
    }
}

}  // namespace uking
