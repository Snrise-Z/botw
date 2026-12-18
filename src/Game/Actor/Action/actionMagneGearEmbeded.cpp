#include "Game/Actor/Action/actionMagneGearEmbeded.h"

#include <basis/seadTypes.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "Game/MagneMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/Constraint/physHingeCs.h"
#include "KingSystem/Physics/Constraint/physMagnesisGearEmbedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physClosestPointQueryWithInfo.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

namespace {

/// Fades out the SLink event held by @a handle, logging the asset key name.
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

}  // namespace

MagneGearEmbeded::MagneGearEmbeded(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MagneGearEmbeded::~MagneGearEmbeded() {
    if (mHingeCs) {
        ksys::phys::Constraint::destroy(mHingeCs);
        mHingeCs = nullptr;
    }

    for (auto*& cs : mGearCs) {
        if (cs) {
            ksys::phys::Constraint::destroy(cs);
            cs = nullptr;
        }
    }

    if (mSoundHandle) {
        delete mSoundHandle;
        mSoundHandle = nullptr;
    }
}

bool MagneGearEmbeded::init_(sead::Heap* heap) {
    auto* actor = mActor;
    if (!actor)
        return false;

    auto* body = actor->getMainBody();
    if (!body)
        return false;

    ksys::phys::HingeCs::Param hinge_param;
    hinge_param.mBodyA = body;
    hinge_param.mBodyGroup = actor->getFieldBodyGroup();
    mHingeCs = ksys::phys::HingeCs::make(hinge_param, heap);

    ksys::phys::MagnesisGearEmbedCs::Param gear_param;
    gear_param.mBodyA = body;
    gear_param.mBodyGroup = actor->getFieldBodyGroup();
    mGearCs[0] = ksys::phys::MagnesisGearEmbedCs::make(gear_param, heap);
    mGearCs[1] = ksys::phys::MagnesisGearEmbedCs::make(gear_param, heap);
    mGearCs[2] = ksys::phys::MagnesisGearEmbedCs::make(gear_param, heap);
    mGearCs[3] = ksys::phys::MagnesisGearEmbedCs::make(gear_param, heap);

    mSoundHandle = new (heap) xlink2::HandleSLink;
    return true;
}

// NON_MATCHING: the compiler did not inline/unroll the attached-body duplicate check the same way
// and placed the temporary matrices at different stack offsets, so the frame size, the stack
// offsets and the instruction schedule differ. The calls and control flow are identical.
void MagneGearEmbeded::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->emitBasicSigOn();

    auto* actor = mActor;
    if (!actor)
        return;

    sead::Vector3f actor_pos;
    actor_pos.x = actor->getMtx()(0, 3);
    actor_pos.y = actor->getMtx()(1, 3);
    actor_pos.z = actor->getMtx()(2, 3);

    ksys::act::ActorLinkConstDataAccess nearest;
    f32 nearest_dist2 = sead::Mathf::maxNumber();
    s32 index = 0;
    while (auto* obj =
               ksys::act::findLinkReferenceObj(actor, "MagneGearAcceptor", "isGuard", &index)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        const sead::Matrix34f& obj_mtx = accessor.getActorMtx();
        const f32 dx = obj_mtx(0, 3) - actor_pos.x;
        const f32 dy = obj_mtx(1, 3) - actor_pos.y;
        const f32 dz = obj_mtx(2, 3) - actor_pos.z;
        const f32 dist2 = dx * dx + dy * dy + dz * dz;
        if (dist2 < nearest_dist2) {
            nearest.acquireActor(accessor);
            nearest_dist2 = dist2;
        }
        ++index;
    }

    if (nearest.getProc()) {
        if (auto* body = actor->getMainBody()) {
            if (body->isAddedToWorld()) {
                if (mHingeCs && sead::IsDerivedFrom<ksys::phys::Constraint>(mHingeCs)) {
                    sead::Matrix34f home_mtx;
                    ksys::act::acc::getHomeMtx(nearest, &home_mtx);
                    const sead::Matrix34f& mtx = actor->getMtx();
                    const f32 z_dot = home_mtx(0, 2) * mtx(0, 2) + home_mtx(1, 2) * mtx(1, 2) +
                                      home_mtx(2, 2) * mtx(2, 2);
                    sead::Vector3f home_pos;
                    ksys::act::acc::getHomePos(nearest, &home_pos);

                    sead::Vector3f axis;
                    if (z_dot > 0.0f) {
                        axis = sead::Vector3f::ez;
                    } else {
                        axis.set(-sead::Vector3f::ez.x, -sead::Vector3f::ez.y,
                                 -sead::Vector3f::ez.z);
                    }

                    const sead::Vector3f pivot{home_mtx(0, 3), home_mtx(1, 3), home_mtx(2, 3)};
                    const sead::Vector3f dir{home_mtx(0, 2), home_mtx(1, 2), home_mtx(2, 2)};
                    mHingeCs->setInBodySpace(sead::Vector3f::zero, pivot, axis, dir);
                    mHingeCs->attachStaticCompoundBody(ksys::act::acc::getFieldBodyGroup(nearest));
                    mHingeCs->enable();
                }
            }
        }

        if (auto* body = actor->getMainBody()) {
            if (body->isAddedToWorld()) {
                ksys::phys::SphereBasedClosestPointQuery query(
                    actor_pos, 3.5f, ksys::phys::ContactLayer::EntityGroundObject,
                    ksys::phys::GroundHit::HitAll, nullptr, 0x80, sead::SafeString::cEmptyString, 0,
                    ksys::phys::LowPriority::No);
                query.getContactPointInfo()->subscribeAllLayers();
                query.execute(false);

                if (query.isSuccess()) {
                    auto* info = query.getContactPointInfo();
                    ksys::phys::RigidBody* attached[4]{};
                    s32 num_attached = 0;
                    auto end = info->end();
                    for (auto it = info->begin(); it != end; ++it) {
                        auto* point = it.getPoint();
                        auto* other = point->body_b;
                        if (!other || other == body || !other->isAddedToWorld())
                            continue;

                        auto* tag = other->getUserTag();
                        if (!tag ||
                            !sead::IsDerivedFrom<ksys::act::PhysicsUserTag, ksys::phys::UserTag>(
                                tag))
                            continue;

                        ksys::act::ActorLinkConstDataAccess acceptor;
                        static_cast<ksys::act::PhysicsUserTag*>(tag)->acquireActor(&acceptor);
                        if (!acceptor.hasTag(ksys::act::tags::CanConnectMagneGear))
                            continue;

                        bool already_attached = false;
                        for (s32 i = 0; i < num_attached; ++i) {
                            if (attached[i] == other) {
                                already_attached = true;
                                break;
                            }
                        }
                        if (already_attached)
                            continue;

                        auto* gear = mGearCs[num_attached < 4 ? num_attached : 0];
                        if (gear && sead::IsDerivedFrom<ksys::phys::Constraint>(gear)) {
                            gear->attachBody(other);

                            sead::Matrix34f body_mtx;
                            body->getTransform(&body_mtx);
                            sead::Matrix34f other_mtx;
                            other->getTransform(&other_mtx);
                            sead::Matrix34f body_mtx2;
                            body->getTransform(&body_mtx2);
                            const sead::Vector3f body_z{body_mtx2(0, 2), body_mtx2(1, 2),
                                                        body_mtx2(2, 2)};
                            const sead::Vector3f com = other->getCenterOfMassInWorld();
                            sead::Matrix34f other_mtx2;
                            other->getTransform(&other_mtx2);
                            const sead::Vector3f other_z{other_mtx2(0, 2), other_mtx2(1, 2),
                                                         other_mtx2(2, 2)};

                            gear->setInWorldSpace(body_mtx, other_mtx, actor_pos, body_z, com,
                                                  other_z, 1.5f, 1.5f);
                            gear->enable();
                            attached[num_attached] = other;
                            ++num_attached;
                        }
                    }
                }

                if (auto* magne_mgr = MagneMgr::instance())
                    magne_mgr->requestCancelMagneGrab();
            }
        }
    }
}

void MagneGearEmbeded::leave_() {
    mActor->emitBasicSigOff();

    if (mHingeCs)
        mHingeCs->disable();
    for (auto* cs : mGearCs) {
        if (cs)
            cs->disable();
    }

    if (mSoundHandle)
        fadeSLink(*mSoundHandle, -1);
}

void MagneGearEmbeded::loadParams_() {}

void MagneGearEmbeded::calc_() {
    mFlags.set(Flag::Changeable);

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Vector3f angular_velocity;
    body->getAngularVelocity(&angular_velocity);
    const f32 speed = angular_velocity.length();

    if (!mSoundHandle)
        return;

    auto* event = mSoundHandle->getEvent();
    if (speed > 0.0f) {
        if (event == nullptr || event->getCreateId() != u32(mSoundHandle->getCreateId()))
            ksys::snd::emitSLink(mActor, "Roll", mSoundHandle);
    } else {
        fadeSLink(*mSoundHandle, -1);
    }
}

}  // namespace uking::action
