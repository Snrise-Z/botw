#include "Game/Actor/actLineBeam.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

namespace {

/// The hit effects to play for each hit effect index.
const char* const cHitEffectNames[] = {"Beam_Top", "Barrier"};

/// xlink2::EventELink::mDelayEmitParam is private and directly follows the Event base, so compute
/// its address instead of accessing the member directly.
xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

}  // namespace

LineBeam::LineBeam(const CreateArg& arg) : BeamBase(arg) {}

LineBeam::~LineBeam() = default;

LineBeam* LineBeam::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) LineBeam(arg);
}

bool LineBeam::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    return BeamBase::prepareInit_(heap, arg);
}

void LineBeam::enterCalcSetup() {
    DynamicActor::enterCalcSetup();
    mHitEffectIdx = -1;
    mHitActorLink.reset();
}

void LineBeam::onEnterCalcInit() {
    BeamBase::onEnterCalcInit();

    auto* body = findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "Beam");
    if (body != nullptr)
        mBeamBody = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body);
}

void LineBeam::preCalc() {
    BeamBase::preCalc();
}

void LineBeam::postCalc() {
    BeamBase::postCalc();
}

bool LineBeam::handleActorMessage(const ksys::Message* message) {
    return DynamicActor::handleActorMessage(message);
}

// NON_MATCHING: register allocation and instruction scheduling of the physics transforms and the
// capsule vertex calculation differ; the operations performed and the values written are identical.
void LineBeam::updateFromSource() {
    sead::Matrix34f mtx;
    if (calcStartMtxFromSource(&mtx)) {
        mMtx = mtx;
        nullsub_4648();
        auto* body = getMainBody();
        if (body != nullptr)
            body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
        if (mBeamBody != nullptr)
            mBeamBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
    } else {
        mBeamBody->getTransform(&mtx);
    }

    BeamBase::updateStartPosFromSource();
    updateLengthAndRaycast();

    if (mBeamBody != nullptr) {
        sead::Matrix34f inv;
        inv.setInverse(mtx);

        sead::Vector3f start;
        start.setMul(inv, mStartPos);
        sead::Vector3f tail;
        tail.setMul(inv, mTailPos);

        if (ksys::act::isPlayerProfile(&mHitActorLink)) {
            const sead::Vector3f diff = start - tail;
            const f32 len = diff.length();
            if (len > 0.0f)
                start = diff * ((len + 0.2f) / len) + tail;
        }

        mBeamBody->setVertices(start, tail);
    }

    BeamBase::updateEffectFromStartPosMaybe();
    updateHitEffect();
}

// NON_MATCHING: the inlined sead::Mathf::chase and the direction scaling are scheduled differently
// and use different registers; the computation and the values stored are identical.
void LineBeam::updateLengthAndRaycast() {
    f32 length = mTargetLength;
    if (mLengthFrames >= 0) {
        const f32 frames = mLengthFrames == 0 ? 1.0f : static_cast<f32>(mLengthFrames);
        sead::Mathf::chase(&mLengthCurrent, mTargetLength,
                           (mTargetLength / frames) * ksys::VFR::instance()->getDeltaFrame());
        length = mLengthCurrent;
    }

    sead::Vector3f end;
    end.setMul(mMtx, mDirection * length);

    sead::Vector3f hit_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    mHasHit = raycastEntityLayersWithHitActor(mTailPos, end, &hit_pos, &mHitNormal,
                                              &mHitMaterialMask, &accessor);

    mHitActorLink.reset();
    if (mHasHit) {
        mStartPos = hit_pos;
        accessor.linkAcquire(&mHitActorLink);
    } else {
        mStartPos = end;
    }
}

// NON_MATCHING: the orthonormal basis and matrix computation keeps more values live in
// callee-saved registers and is scheduled differently; the fields written are identical.
void LineBeam::updateHitEffect() {
    if (!mHasHit) {
        changeHitEffect(-1);
        return;
    }

    auto* tail_event = mTailEffectHandle.getEvent();
    if (tail_event == nullptr ||
        tail_event->getCreateId() != u32(mTailEffectHandle.getCreateId()) ||
        tail_event->getBitFlag().isOnBit(4)) {
        changeHitEffect(-1);
        return;
    }

    const bool holy_wall =
        mHitMaterialMask.getMaterial() == ksys::phys::Material::Barrier &&
        sead::SafeString(mHitMaterialMask.getSubMaterialName()) == sead::SafeString("HolyWall");
    changeHitEffect(holy_wall ? 1 : 0);

    auto* event = mHitEffectELink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mHitEffectELink.getCreateId())) {
        const sead::Vector3f normal = mHitNormal;
        sead::Vector3f axis(0.0f, 0.0f, 1.0f);
        if (sead::Mathf::abs(normal.z) > 0.999f)
            axis.set(1.0f, 0.0f, 0.0f);

        sead::Vector3f x_axis = normal.cross(axis);
        x_axis.normalize();
        sead::Vector3f z_axis = x_axis.cross(normal);
        z_axis.normalize();

        auto* params = getDelayEmitParam(event);
        params->matrix34f.setRow(0, sead::Vector4f(x_axis.x, normal.x, z_axis.x, mStartPos.x));
        params->matrix34f.setRow(1, sead::Vector4f(x_axis.y, normal.y, z_axis.y, mStartPos.y));
        params->matrix34f.setRow(2, sead::Vector4f(x_axis.z, normal.z, z_axis.z, mStartPos.z));
        params->scale = sead::Vector3f::ones;
        params->flag1.setBit(3);
    }

    auto* sound_event = mHitEffectSLink.getEvent();
    if (sound_event != nullptr &&
        sound_event->getCreateId() == u32(mHitEffectSLink.getCreateId())) {
        // EventSLink's flag word and position are private in the xlink2 header.
        auto* base = reinterpret_cast<u8*>(sound_event) + sizeof(xlink2::Event);
        auto* bits = reinterpret_cast<u16*>(base);
        bits[0] |= 0x100;
        *reinterpret_cast<sead::Vector3f*>(base + 0x24) = mStartPos;
        bits[1] |= 0x100;
    }
}

void LineBeam::setDirection(const sead::Vector3f& dir) {
    mCS.lock();
    mDirection = dir;
    mCS.unlock();
}

void LineBeam::getStartPos(sead::Vector3f* out) {
    out->set(mStartPos);
}

void LineBeam::resetLength() {
    mLengthCurrent = 0.0f;
}

// NON_MATCHING: register allocation of the query arguments and the hit actor tag cast differs;
// the calls made and the values written are identical.
bool LineBeam::raycastEntityLayersWithHitActor(const sead::Vector3f& start,
                                               const sead::Vector3f& end, sead::Vector3f* hit_pos,
                                               sead::Vector3f* hit_normal,
                                               ksys::phys::MaterialMask* material_mask,
                                               ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* group_handler =
        getActorPhysicsSystemGroupHandler(this, ksys::phys::ContactLayerType::Entity);
    ksys::phys::RayCastBodyQuery query(group_handler, ksys::phys::GroundHit::HitAll);

    auto* ignored =
        getSystemGroupHandlerFromProcLink(&mOwnerLink, ksys::phys::ContactLayerType::Entity);
    if (ignored != nullptr)
        query.addIgnoredGroup(ignored);

    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityNPC);
    query.enableLayer(ksys::phys::ContactLayer::EntityPlayer);
    query.enableLayer(ksys::phys::ContactLayer::EntityRagdoll);
    query.enableLayer(ksys::phys::ContactLayer::EntityTree);

    query.setStartAndEnd(start, end);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    if (hit_pos != nullptr)
        query.getHitPosition(hit_pos);
    if (hit_normal != nullptr)
        query.getHitNormal(hit_normal);
    if (material_mask != nullptr)
        *material_mask = query.getMaterialMask();

    if (accessor != nullptr) {
        if (auto* body = query.getHitRigidBody()) {
            auto* tag = body->getUserTag();
            if (tag != nullptr) {
                if (auto* physics_tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(tag))
                    physics_tag->acquireActor(accessor);
            }
        }
    }

    return true;
}

// NON_MATCHING: register allocation of the xlink fade calls and of the emitted effect handles
// differs; the calls made and the arguments passed are identical.
void LineBeam::changeHitEffect(s32 idx) {
    if (mHitEffectIdx == idx)
        return;

    mHitEffectIdx = idx;

    auto* elink_event = mHitEffectELink.getEvent();
    if (elink_event != nullptr &&
        elink_event->getCreateId() == u32(mHitEffectELink.getCreateId())) {
        auto* user = elink_event->getUserInstance();
        user->checkAndErrorCallInCalc(
            "HandleELink::fade(%s)",
            xlink2::solveOffset<char>(elink_event->getAssetCallTable()->keyNamePos));
        user->printLogFadeOrKill(
            elink_event, "HandleELink::fade(%s)",
            xlink2::solveOffset<char>(elink_event->getAssetCallTable()->keyNamePos));
        elink_event->fade(-1);
    }

    auto* slink_event = mHitEffectSLink.getEvent();
    if (slink_event != nullptr &&
        slink_event->getCreateId() == u32(mHitEffectSLink.getCreateId())) {
        auto* user = slink_event->getUserInstance();
        user->checkAndErrorCallInCalc(
            "HandleSLink::fade(%s)",
            xlink2::solveOffset<char>(slink_event->getAssetCallTable()->keyNamePos));
        user->printLogFadeOrKill(
            slink_event, "HandleSLink::fade(%s)",
            xlink2::solveOffset<char>(slink_event->getAssetCallTable()->keyNamePos));
        slink_event->fade(-1);
    }

    if (idx != -1) {
        const char* name = cHitEffectNames[idx];
        mHitEffectELink = ksys::eft::searchAndEmitELink(this, name);
        ksys::snd::emitSLink(this, name, &mHitEffectSLink);
    }
}

}  // namespace uking::act
