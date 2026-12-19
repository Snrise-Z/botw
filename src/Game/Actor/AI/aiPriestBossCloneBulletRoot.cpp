#include "Game/Actor/AI/aiPriestBossCloneBulletRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"

namespace uking::ai {

PriestBossCloneBulletRoot::PriestBossCloneBulletRoot(const InitArg& arg)
    : PriestBoss(arg), mMessageSender(&getActor()->getMessageTransceiver()) {}

PriestBossCloneBulletRoot::~PriestBossCloneBulletRoot() = default;

// The receiver is only ever destroyed as a member of this class; defining its destructor here
// keeps it visible to the inliner while still emitting the out-of-line destructor symbol.
MessageReceiverPriestBossCloneBulletThrow::~MessageReceiverPriestBossCloneBulletThrow() = default;

bool PriestBossCloneBulletRoot::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

void PriestBossCloneBulletRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    uking::act::restoreTgtBodyContactLayer(getActor());
    changeChild("待機");

    mTimer.reset(360.0f);
    mMessageReceiver.mReceived = false;
    mMessageReceiver.mLink.reset();
    // Bind to a base reference so the resetPayload() call stays virtual, as in the original.
    uking::act::MessageReceiverLink& receiver = mMessageReceiver;
    receiver.resetPayload();
    mIsOnGround = false;

    if (auto* body = getActor()->getMainBody()) {
        const u32 ground_hit_mask =
            ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::Giant);
        body->setGroundHitMask(body->getContactLayer(), ground_hit_mask);
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
    }

    if (auto* body = getActor()->getPhysicsMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
}

void PriestBossCloneBulletRoot::leave_() {
    PriestBoss::leave_();
}

void PriestBossCloneBulletRoot::loadParams_() {
    PriestBoss::loadParams_();
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossCloneBulletRoot::handleMessage_(const ksys::Message& message) {
    return !mMessageReceiver.receive(message);
}

// NON_MATCHING: codegen only. The matrix helper is inlined at all three call sites (the original
// calls it from two of them), the command branches are laid out in a different order, and some
// values are held in a different register class. The same operations are performed in the same
// order on the same data.
void PriestBossCloneBulletRoot::calc_() {
    PriestBoss::calc_();

    if (isCurrentChild("待機")) {
        if (mMessageReceiver.mReceived) {
            if (mMessageReceiver.mPayload.mCommand == 0) {
                sead::Vector3f pos = getActor()->getMtx().getTranslation();
                uking::act::approachVec3FrameRateAdjusted(&pos, mMessageReceiver.mPayload.mPos,
                                                          0.05f, 1.0f, 0.0f);
                if (auto* body = getActor()->getMainBody())
                    body->changePosition(pos, ksys::phys::KeepAngularVelocity(true));
            } else if (mMessageReceiver.mPayload.mCommand == 1) {
                if (auto* body = getActor()->getPhysicsMainBody()) {
                    body->setLinearVelocity(sead::Vector3f::zero);
                    body->setAngularVelocity(sead::Vector3f::zero);
                }

                ksys::act::ActorLinkConstDataAccess bulletAccessor;
                mBulletLink = mMessageReceiver.mPayload.mBulletLink;
                ksys::act::acquireActor(&mBulletLink, &bulletAccessor);
                const sead::Vector3f pos = ksys::act::acc::getField44C_Vec3(bulletAccessor);

                auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
                    *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));

                ksys::act::ActorLinkConstDataAccess entryAccessor;
                if (unit && unit->acquireEntryActor(1, &entryAccessor)) {
                    sead::Matrix34f mtx;
                    makeMtxFromHorizontalDirAndPos(mtx, entryAccessor.getActorMtx().getBase(2),
                                                   getActor()->getMtx().getTranslation());
                    getActor()->setMtx(mtx, true, true);
                    getActor()->onMtxUpdated();
                }

                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(pos, "TargetPos", -1);
                mMessageReceiver.mReceived = false;
                mMessageReceiver.mLink.reset();
                // Bind to a base reference so the resetPayload() call stays virtual, as in the
                // original.
                uking::act::MessageReceiverLink& receiver = mMessageReceiver;
                receiver.resetPayload();
                changeChild("受信", &pack);
            }
        }
    } else if (isCurrentChild("受信")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mBulletLink, &accessor);
        const sead::Vector3f pos = ksys::act::acc::getField44C_Vec3(accessor);

        getCurrentChild()->setDynamicParam(pos, "TargetPos");

        sead::Matrix34f mtx;
        makeMtxFromHorizontalDirAndPos(mtx, getActor()->getVelocity(),
                                       getActor()->getMtx().getTranslation());
        getActor()->setMtx(mtx, true, true);
        getActor()->onMtxUpdated();
    }

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

    if (!mIsOnGround) {
        if (uking::act::isBgGroundHit(getActor(), false)) {
            mIsOnGround = true;

            if (auto* contact = uking::act::getOnGroundContactForActor(getActor(), 0)) {
                sead::Matrix34f mtx;
                makeMtxFromHorizontalDirAndPos(mtx, getActor()->getVelocity(), contact->position);
                getActor()->setMtx(mtx, true, true);
                getActor()->onMtxUpdated();
            }

            if (auto* body = getActor()->getPhysicsMainBody()) {
                body->setLinearVelocity(sead::Vector3f::zero);
                body->setAngularVelocity(sead::Vector3f::zero);
                body->changeMotionType(ksys::phys::MotionType::Fixed);
            }

            auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
                *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
            if (unit) {
                mMessageSender.mPayload.mLock.lock();
                mMessageSender.mPayload.mCommand = 3;
                mMessageSender.mPayload.mIsDone = 1;
                mMessageSender.mPayload.mLink.acquire(getActor(), false);
                mMessageSender.mPayload.mLock.unlock();

                ksys::act::ActorLinkConstDataAccess accessor;
                if (unit->acquireActor(&accessor))
                    mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
            }
        }
    } else {
        if (auto* as_list = getActor()->getASList())
            as_list->setSequenceWeight(0, 0, 0.0f);

        auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
            *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
        if (unit && unit->isPairedEntryActorInCalc(getActor())) {
            getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    if (mMessageReceiver.mReceived) {
        mMessageReceiver.mReceived = false;
        mMessageReceiver.mLink.reset();
        // Bind to a base reference so the resetPayload() call stays virtual, as in the original.
        uking::act::MessageReceiverLink& receiver = mMessageReceiver;
        receiver.resetPayload();
    }
}

// NON_MATCHING: codegen only. The normalized direction components are held in floating-point
// registers and loaded with floating-point loads, whereas the original keeps them in general-
// purpose registers and copies them through integer loads and stores. The same arithmetic is
// performed on the same data.
void PriestBossCloneBulletRoot::makeMtxFromHorizontalDirAndPos(sead::Matrix34f& mtx,
                                                               const sead::Vector3f& dir,
                                                               const sead::Vector3f& pos) {
    sead::Vector3f hdir(dir.x, 0.0f, dir.z);
    if (hdir.normalize() <= 0.0f) {
        hdir.set(getActor()->getMtx().m[0][2], 0.0f, getActor()->getMtx().m[2][2]);
        if (hdir.normalize() <= 0.0f) {
            hdir.set(getActor()->getMtx().m[0][1], 0.0f, getActor()->getMtx().m[2][1]);
            hdir.normalize();
        }
    }

    const sead::Vector3f up = sead::Vector3f::ey;
    const sead::Vector3f side = up.cross(hdir);

    mtx.m[0][0] = side.x;
    mtx.m[1][0] = side.y;
    mtx.m[2][0] = side.z;
    mtx.m[0][1] = up.x;
    mtx.m[1][1] = up.y;
    mtx.m[2][1] = up.z;
    mtx.m[0][2] = hdir.x;
    mtx.m[1][2] = hdir.y;
    mtx.m[2][2] = hdir.z;
    mtx.m[0][3] = pos.x;
    mtx.m[1][3] = pos.y;
    mtx.m[2][3] = pos.z;
}

}  // namespace uking::ai
