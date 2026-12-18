#include "Game/Actor/MagneComponent.h"

#include <aal/Handle.h>
#include <aal/SoundSource.h>
#include <aal/SpatialSetting.h>
#include <cfloat>
#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/LineMarkerExtraParam.h"
#include "KingSystem/XLink/SLinkEventParams.h"

namespace uking {

bool isCurrentMapDungeon126() {
    return ksys::StageInfo::getCurrentMapType() == "CDungeon" &&
           ksys::StageInfo::getCurrentMapName() == "Dungeon126";
}

namespace {

/// Message that cancels the Magnesis grab of the receiving actor. The sender class has not been
/// decompiled yet, so the message type is spelled out here.
constexpr u32 cMagneGrabCancelMessageType = 0x080000b4;

bool isHandleValid(xlink2::Handle& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// Sets the sound's volume scale and marks it as explicitly set.
void setSLinkVolume(xlink2::HandleSLink& handle, f32 volume) {
    auto* params = ksys::xlink::getSLinkEventParams(handle.getEvent());
    params->bitFlag1 |= 1;
    params->volumeScale = volume;
    params->bitFlag2 |= 1;
}

/// Sets the sound's pitch scale and marks it as explicitly set.
void setSLinkPitch(xlink2::HandleSLink& handle, f32 pitch) {
    auto* params = ksys::xlink::getSLinkEventParams(handle.getEvent());
    params->bitFlag1 |= 1 << 2;
    params->pitchScale = pitch;
    params->bitFlag2 |= 1 << 2;
}

xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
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

/// Fades the SLink event held by @a handle, logging the asset key name.
void fadeSLink(xlink2::HandleSLink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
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
    auto* extra = ksys::xlink::getLineMarkerExtraParam(param);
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

// NON_MATCHING: only register and stack slot allocation differ, and the compiler groups the
// marker's scale stores differently from the original.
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
            // Without ground the line spans the whole downward ray.
            if (isHandleValid(line2))
                setLineMarkerLength(line2, start.y - (start.y + displacement.y));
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

// NON_MATCHING: only register allocation and stack spilling differ. The compiler keeps the
// grab position, force components and several intermediates in registers where the original
// spills them to the stack, so the frame is smaller; every computation and call is identical.
void MagneComponent::applyMagneForceToRigidBody(MagneMgr::GrabState* grab_state) {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    f32 damp_and_vel_rate[2];
    MagneMgr::instance()->getMagneForceDampAndVelRate(damp_and_vel_rate);
    const f32 damp = damp_and_vel_rate[0];
    const f32 vel_rate = damp_and_vel_rate[1];

    sead::Vector3f grab_pos;
    bool used_world_pos = true;
    getMagneGrabPos(&grab_pos, &used_world_pos);

    sead::Vector3f body_vel;
    body->getLinearVelocity(&body_vel);

    const sead::Vector3f& force_pos = MagneMgr::instance()->getMagneForcePos();
    const f32 rotation_scale = grab_state->mRotationScale;

    sead::Vector3f grabbed_vel = grab_state->mVec2;
    const f32 grabbed_vel_len = grabbed_vel.length();
    if (grabbed_vel_len > 0.0f)
        grabbed_vel /= grabbed_vel_len;

    const bool has_constraint = body->hasConstraintWithUserData();

    if (has_constraint || grab_state->mVec2.y - body_vel.y <= 0.5f) {
        if (grabbed_vel_len * -10.0f <= grabbed_vel.dot(body_vel)) {
            sead::Mathf::chase(&grab_state->mRotationZ, 1.0f,
                               ksys::VFR::instance()->getDeltaFrame() * 0.1f);
            mFlags.setBitOff(4);
            mFlags.setBitOn(5);
        } else {
            sead::Mathf::chase(&grab_state->mRotationZ, 0.0f,
                               ksys::VFR::instance()->getDeltaFrame() * 0.1f);
            mFlags.setBitOff(4);
            mFlags.setBitOff(5);
        }
    } else {
        sead::Mathf::chase(&grab_state->mRotationZ, 1.0f,
                           ksys::VFR::instance()->getDeltaFrame() * 0.1f);
        mFlags.setBitOn(4);
        mFlags.setBitOff(5);
    }

    const f32 body_vel_y = body_vel.y;
    f32 force_x = (force_pos.x - grab_pos.x) * vel_rate * rotation_scale - damp * body_vel.x;
    f32 force_z = (force_pos.z - grab_pos.z) * vel_rate * rotation_scale - damp * body_vel.z;

    const f32 body_vel_len = body_vel.length();
    if (body_vel_len > 0.0f)
        body_vel /= body_vel_len;

    const f32 max_speed = static_cast<s32>(mActor->mMagneForceFlags.getDirect()) > 0 ? 6.5f : 25.0f;
    const f32 rotation_amount = sead::Mathf::max(grab_state->mRotationZ, 0.1f);
    const f32 speed = rotation_amount * sead::Mathf::min(max_speed, body_vel_len);
    body_vel *= speed;
    body->setLinearVelocity(body_vel);

    f32 mass = body->getMass();
    if (sead::Mathf::abs(mass) > FLT_MAX)
        mass = 10000.0f;

    f32 force_len = sead::Mathf::sqrt(force_x * force_x + force_z * force_z);
    if (force_len > 0.0f) {
        force_x /= force_len;
        force_z /= force_len;
    }
    const f32 force_len_clamped = sead::Mathf::clamp(force_len, -4.0f, 4.0f);

    const f32 impulse_scale = has_constraint ? 2.0f : 1.0f;
    const f32 force_y = (force_pos.y - grab_pos.y) * vel_rate * rotation_scale - damp * body_vel_y;
    const sead::Vector3f impulse(
        impulse_scale * force_x * rotation_amount * force_len_clamped * mass,
        force_y * impulse_scale * mass,
        impulse_scale * force_z * rotation_amount * force_len_clamped * mass);

    if (!used_world_pos)
        body->applyPointImpulse(impulse, grab_pos);
    else
        body->applyLinearImpulse(impulse);

    body->getLinearVelocity(&grab_state->mVec2);
}

// NON_MATCHING: only code generation differs. The compiler picks branch chains where the
// original uses jump tables for the direction and basis switches, allocates registers and
// inlines the contact-point iterator differently; all computations and calls are identical.
void MagneComponent::applyMagnesisRotationTowardPlayer(MagneMgr::GrabState* grab_state) {
    if (static_cast<s32>(mActor->mMagneForceFlags.getDirect()) > 0)
        return;

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    const auto motion_type = body->getMotionType();
    if (static_cast<u32>(motion_type) - 1u < 2u)
        return;

    if (ksys::act::hasTag(mActor, 0xb00b1821))
        return;

    if (body->isConstrainedToNonDynamicBody(1))
        return;

    sead::Vector3f ang_vel;
    body->getAngularVelocity(&ang_vel);
    sead::Vector3f lin_vel;
    body->getLinearVelocity(&lin_vel);

    const sead::Vector3f& player_pos = act::getPlayerPosition();
    const sead::Matrix34f& actor_mtx = mActor->getMtx();

    sead::Vector3f to_player(player_pos.x - actor_mtx.m[0][3], 0.0f,
                             player_pos.z - actor_mtx.m[2][3]);
    const f32 to_player_len = to_player.length();
    if (to_player_len > 0.0f)
        to_player /= to_player_len;

    sead::Vector3f axis_a(actor_mtx.m[0][0], 0.0f, actor_mtx.m[2][0]);
    const f32 axis_a_len = axis_a.length();
    if (axis_a_len > 0.0f)
        axis_a /= axis_a_len;

    sead::Vector3f axis_b(actor_mtx.m[0][2], 0.0f, actor_mtx.m[2][2]);
    const f32 axis_b_len = axis_b.length();
    if (axis_b_len > 0.0f)
        axis_b /= axis_b_len;

    f32 best;
    if (mFlags.isBitOn(11)) {
        best = -1.0f;
    } else {
        const f32 d = to_player.x * axis_b.x + to_player.z * axis_b.z;
        if (d >= 1.0f) {
            best = -1.0f;
            if (d > -1.0f) {
                grab_state->mPlayerDirIndex = 1;
                best = d;
            }
        } else {
            best = -d;
            grab_state->mPlayerDirIndex = 0;
            if (-d < d) {
                grab_state->mPlayerDirIndex = 1;
                best = d;
            }
        }
    }

    if (!mFlags.isBitOn(12)) {
        const f32 d = to_player.x * axis_a.x + to_player.z * axis_a.z;
        if (best < -d) {
            grab_state->mPlayerDirIndex = 2;
            best = -d;
        }
        if (best < d)
            grab_state->mPlayerDirIndex = 3;
    }

    sead::Vector3f dir;
    switch (grab_state->mPlayerDirIndex) {
    case 0:
        dir.x = -to_player.x;
        dir.z = -to_player.z;
        break;
    case 1:
        dir.x = to_player.x;
        dir.z = to_player.z;
        break;
    case 2:
        dir.x = to_player.z;
        dir.z = -to_player.x;
        break;
    case 3:
        dir.x = -to_player.z;
        dir.z = to_player.x;
        break;
    }

    sead::Vector3f up = sead::Vector3f::ey;
    if (mFlags.isBitOn(13) && actor_mtx.m[1][1] < 0.0f)
        up = -up;

    sead::Matrix34f target_mtx;
    if (up.y > 0.0f) {
        target_mtx.m[0][0] = dir.z;
        target_mtx.m[0][1] = up.x;
        target_mtx.m[0][2] = dir.x;
        target_mtx.m[1][0] = 0.0f;
        target_mtx.m[1][1] = up.y;
        target_mtx.m[1][2] = 0.0f;
        target_mtx.m[2][0] = -dir.x;
        target_mtx.m[2][1] = up.z;
        target_mtx.m[2][2] = dir.z;
    } else {
        switch (grab_state->mPlayerDirIndex) {
        case 0:
        case 1:
            target_mtx.m[0][0] = -dir.z;
            target_mtx.m[0][1] = up.x;
            target_mtx.m[0][2] = dir.x;
            target_mtx.m[1][0] = -up.x;
            target_mtx.m[1][1] = up.y;
            target_mtx.m[1][2] = 0.0f;
            target_mtx.m[2][0] = dir.x;
            target_mtx.m[2][1] = up.z;
            target_mtx.m[2][2] = dir.z;
            break;
        case 2:
        case 3:
            target_mtx.m[0][0] = dir.z;
            target_mtx.m[0][1] = up.x;
            target_mtx.m[0][2] = -dir.x;
            target_mtx.m[1][0] = 0.0f;
            target_mtx.m[1][1] = up.y;
            target_mtx.m[1][2] = up.x;
            target_mtx.m[2][0] = -dir.x;
            target_mtx.m[2][1] = up.z;
            target_mtx.m[2][2] = -dir.z;
            break;
        }
    }

    const sead::Vector3f body_pos = body->getPosition();
    target_mtx.m[0][3] = body_pos.x;
    target_mtx.m[1][3] = body_pos.y;
    target_mtx.m[2][3] = body_pos.z;

    sead::Vector3f comp_ang_vel;
    body->computeAngularVelocity(&comp_ang_vel, target_mtx);

    f32 corr_x = comp_ang_vel.x - ang_vel.x;
    f32 corr_y = comp_ang_vel.y - ang_vel.y;
    f32 corr_z = comp_ang_vel.z - ang_vel.z;
    if (!mFlags.isBitOn(4)) {
        const sead::Vector3f cross = to_player.cross(lin_vel);
        corr_x += cross.x * 0.35f;
        corr_y += cross.y * 0.35f;
        corr_z += cross.z * 0.35f;
    }

    const f32 factor = grab_state->mRotationZ * 0.13f + 0.02f;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    sead::Vector3f new_ang_vel(ang_vel.x + factor * corr_x * delta,
                               ang_vel.y + factor * corr_y * delta,
                               ang_vel.z + factor * corr_z * delta);

    const f32 new_len = new_ang_vel.length();
    if (new_len > 0.0f)
        new_ang_vel /= new_len;
    new_ang_vel *= sead::Mathf::clamp(new_len, -2.0f, 2.0f);
    body->setAngularVelocity(new_ang_vel);

    if (auto* contact_info = body->getContactPointInfo()) {
        for (const auto& contact : *contact_info)
            (void)contact;
    }

    body->setGravityFactor(0.0f);
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The compiler
// reassociates the matrix multiply and drops a dead translation store, so the function is a
// little shorter; the computed position is identical.
void MagneComponent::getMagneGrabPos(sead::Vector3f* pos, bool* out_valid) {
    if (auto* param = mActor->getParam()) {
        if (auto* model_list = param->getRes().mModelList) {
            ksys::act::InfoData::Locator locator;
            if (model_list->getLocatorInfo(&locator,
                                           ksys::act::InfoData::Locator::Type::MagnePos)) {
                if (auto* model = mActor->getModel()) {
                    const sead::Vector3f& scale = model->getScale();
                    sead::Vector3f grab_pos = locator.pos;
                    grab_pos.x *= scale.x;
                    grab_pos.y *= scale.y;
                    grab_pos.z *= scale.z;
                    grab_pos.mul(model->getMatrix());
                    *pos = grab_pos;
                    if (out_valid)
                        *out_valid = false;
                    return;
                }
            }
        }
    }

    mActor->getWorldPos(pos);
    if (out_valid)
        *out_valid = true;
}

void MagneComponent::killMagneMarkerEffects(MagneMgr::GrabState* grab_state) {
    killELink(grab_state->mMagneMarkerGround);
    killELink(grab_state->mMagneMarkerLine1);
    killELink(grab_state->mMagneMarkerLine2);
}

void MagneComponent::stopMagneCatchSound(MagneMgr::GrabState* grab_state, bool play_release_sound) {
    if (!isHandleValid(grab_state->mMagneCatchSound))
        return;

    fadeSLink(grab_state->mMagneCatchSound, -1);

    if (!mFlags.isBitOn(3))
        return;

    if (play_release_sound) {
        auto handle = ksys::snd::searchAndEmitSLink(
            ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneCatchRelease", false);

        sead::Vector3f pos = sead::Vector3f::zero;
        if (mActor)
            pos = mActor->getMtx().getTranslation();

        if (isHandleValid(handle)) {
            auto* event = static_cast<xlink2::EventSLink*>(handle.getEvent());
            event->setPos(pos);
            if (auto* executor = event->getAliveAssetExecutor()) {
                auto* sound =
                    reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
                if (sound)
                    sound->getSpatialSetting().setActorPositioning(pos, sead::Vector3f::ones);
            }
        }
    }

    mFlags.setBitOff(3);
}

bool MagneComponent::handleActorMessage(const ksys::Message* message) {
    if (message->getType().value == cMagneGrabCancelMessageType) {
        auto* mgr = MagneMgr::instance();
        if (mgr) {
            if (mgr->mGrabbedComponent.load() == this) {
                endMagneGrab(&mgr->mGrabState, 1);
                return true;
            }
            return false;
        }
    }

    if (!isMagneGrabbed())
        return false;

    auto* mgr = MagneMgr::instance();
    if (!mgr || mgr->mGrabbedComponent.load() != this)
        return false;

    auto& grab_state = mgr->mGrabState;
    if (grab_state.mFollowRatio.receive(*message) & 1) {
        const f32 ratio = grab_state.mFollowRatio.getFollowRatio();
        if (isMagneGrabbed()) {
            auto* current_mgr = MagneMgr::instance();
            if (current_mgr && current_mgr->mGrabbedComponent.load() == this)
                current_mgr->mGrabState.mRotationScale = ratio;
        }

        act::MessageReceiverLink& receiver = grab_state.mFollowRatio;
        receiver.mReceived = false;
        receiver.mLink.reset();
        receiver.resetPayload();
    }

    return false;
}

}  // namespace uking
