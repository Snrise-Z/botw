#include "Game/Actor/AI/aiSiteBossSwordIronPileRoot.h"

#include <math/seadQuat.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// Received when the sword boss signals that this actor should disappear.
static constexpr u32 cDisappearMessageType = 0x08000004;
// The generic "sleep" message.
static constexpr u32 cSleepMessageType = 0x03000007;
// Requests that the linked actor be placed at this actor's transform.
static constexpr u32 cPlaceMessageType = 0x0800005b;

// NON_MATCHING: the eft::Effect member is zeroed with four separate stores instead of two
// 16-byte block stores, because each xlink handle's constructor leaves its trailing padding
// live; only the store width/merging differs.
SiteBossSwordIronPileRoot::SiteBossSwordIronPileRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossSwordIronPileRoot::~SiteBossSwordIronPileRoot() {
    if (mLinkedActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinkedActorLink, &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    if (mEffect.isValid(1))
        mEffect.fadeXLink();
}

// NON_MATCHING: the store that installs the local ActorInstParams vtable and one operand store
// are scheduled at different points; the instructions and behaviour are otherwise identical.
bool SiteBossSwordIronPileRoot::init_(sead::Heap* heap) {
    if (isActorSpawnBlocked())
        return true;

    uking::act::ActorInstParams params;
    params->add(*mAttackPower_m, "AttackPower");
    params->add(*mAttackPowerForPlayer_m + *mAddAtkPower_m, "AttackPowerForPlayer");
    params->add(*mAtMinDamage_m, "AtMinDamage");

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        mActorName_m.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
        false);
    if (actor == nullptr)
        return true;

    mLinkedActorLink.acquire(actor, false);
    return true;
}

void SiteBossSwordIronPileRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitTimer.reset(*mFallWaitCount_s, -1.0f);
    mFallSpeed = 0.0f;
    mFallAngle = sead::GlobalRandom::instance()->getF32() * (sead::Mathf::pi() * 2.0f);

    if (auto* body = getActor()->getMainBody(); body != nullptr) {
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    changeChild("待機");
    mDisappearRequested = false;
    mPlaceRequested = false;
    mIsPlaced = false;
}

void SiteBossSwordIronPileRoot::leave_() {
    if (getActor()->getConnectedCalcChild() == nullptr)
        return;

    getActor()->resetConnectedCalcChild(false);

    if (!mLinkedActorLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLinkedActorLink, &accessor);
    if (accessor.isStateCalc())
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

// NON_MATCHING: the vtable and string pointers of the temporary SafeStrings passed to
// isCurrentChild are stored individually for one call and merged for another; store scheduling
// only.
void SiteBossSwordIronPileRoot::calc_() {
    if (mDisappearRequested) {
        mPlaceRequested = false;

        if (mLinkedActorLink.hasProc()) {
            if (getActor()->getConnectedCalcChild() != nullptr)
                getActor()->resetConnectedCalcChild(false);

            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mLinkedActorLink, &accessor);
            if (accessor.isStateCalc())
                accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }

        if (mEffect.isValid(1))
            mEffect.fadeXLink();

        changeChild("消滅");
        return;
    }

    if (mIsPlaced && mLinkedActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinkedActorLink, &accessor);

        if (accessor.isStateCalc()) {
            auto* magne = getActor()->getMagneComponent();
            if (magne == nullptr || !magne->isMagneGrabbed()) {
                if (mEffect.isValid(1))
                    mEffect.fadeXLink();
            } else if (getActor()->getConnectedCalcChild() != nullptr && !mEffect.isValid(1)) {
                ksys::xlink::xlinkSearchAndEmit(getActor(), "SignWithGloved",
                                                ksys::xlink::SearchType::SLink, &mEffect);
            }
        } else {
            if (mEffect.isValid(1))
                mEffect.fadeXLink();

            auto* magne = getActor()->getMagneComponent();
            if (magne == nullptr || magne->isMagneGrabbed()) {
                mMagneGrabTimer.reset(90.0f, -1.0f);
            } else {
                mMagneGrabTimer.update();
                if (mMagneGrabTimer.value <= sead::Mathf::epsilon()) {
                    changeChild("消滅");
                    return;
                }
            }
        }
    }

    if (isCurrentChild("刺さる") && mPlaceRequested) {
        mPlaceRequested = false;
        placeLinkedActorAtSelf();
    }

    if (isCurrentChild("待機")) {
        mWaitTimer.update();
        if (mWaitTimer.value <= sead::Mathf::epsilon()) {
            mFallSpeed = 0.0f;
            changeChild("落下");
        }
    } else if (isCurrentChild("落下")) {
        updateRigidBodyPose();

        sead::Vector3f contact;
        if (!getNearestContactPoint(&contact))
            return;

        if (auto* body = getActor()->getMainBody(); body != nullptr) {
            body->changeMotionType(ksys::phys::MotionType::Keyframed);
            sead::Vector3f pos = contact;
            pos.y += 1.0f;
            body->setPosition(pos);
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }

        ksys::snd::searchAndEmitSLink(getActor(), "StickGround", false);
        changeChild("刺さる");
    }
}

void SiteBossSwordIronPileRoot::placeLinkedActorAtSelf() {
    sead::Matrix34f mtx = getActor()->getMtx();
    sead::Vector3f scale = sead::Vector3f::ones;

    if (mLinkedActorLink.hasProc()) {
        auto* magne = getActor()->getMagneComponent();
        if (magne != nullptr && magne->isMagneGrabbed())
            scale *= 1.5f;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinkedActorLink, &accessor);
        if (!accessor.isStateCalc()) {
            accessor.setThisActorAsChild(getActor(), false);
            accessor.setProperties(mtx, nullptr, nullptr, &scale, false, 0, -1);
        }

        mIsPlaced = true;
        mMagneGrabTimer.reset(90.0f, -1.0f);
    }
}

// NON_MATCHING: the inlined quaternion/matrix arithmetic is scheduled and register-allocated
// differently; the rotations, the smoothed fall offset and the resulting transform are identical.
void SiteBossSwordIronPileRoot::updateRigidBodyPose() {
    ksys::VFR::lerp(&mFallSpeed, *mFallSpeed_s, 0.03f);

    auto* body = getActor()->getMainBody();
    if (body == nullptr)
        return;

    sead::Vector3f dir(0.0f, -1.0f, 0.0f);
    sead::Quatf quat;
    sead::Matrix33f rot;
    quat.setAxisRadian(sead::Vector3f(1.0f, 0.0f, 0.0f), *mSlopeRate_s);
    rot.fromQuat(quat);
    dir.rotate(rot);
    quat.setAxisRadian(sead::Vector3f::ey, mFallAngle);
    rot.fromQuat(quat);
    dir.rotate(rot);

    const sead::Vector3f& actor_pos = getActor()->getMtx().getTranslation();
    sead::Vector3f offset = dir * mFallSpeed;
    sead::Vector3f pos = actor_pos + offset;

    sead::Vector3f up = offset;
    up.normalize();
    up.negate();

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, sead::Vector3f::ez, up, pos);
    body->changePositionAndRotation(mtx);
}

// NON_MATCHING: physContactPointInfo.h defines the end-iterator constructor inline, so the
// compiler folds its index into the contact point count instead of materialising the iterator;
// the loop and result are identical.
bool SiteBossSwordIronPileRoot::getNearestContactPoint(sead::Vector3f* out) {
    auto* body = getActor()->getMainBody();
    if (body == nullptr || !body->isAddedToWorld())
        return false;

    auto* info = body->getContactPointInfo();
    if (info == nullptr || info->getNumContactPoints() == 0)
        return false;
    if (info->begin() == info->end())
        return false;

    const sead::Vector3f& actor_pos = getActor()->getMtx().getTranslation();

    f32 best = 100.0f;
    const auto end = info->end();
    for (auto it = info->begin(); it != end; ++it) {
        sead::Vector3f point;
        it.getPointPosition(&point, ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

        const f32 dist = (point - actor_pos).length();
        if (dist < best) {
            *out = point;
            best = dist;
        }
    }

    return true;
}

bool SiteBossSwordIronPileRoot::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (msg == nullptr)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value == cDisappearMessageType ||
        msg->getType().value == cSleepMessageType) {
        mDisappearRequested = true;
        return true;
    }

    if (msg->getType().value == cPlaceMessageType) {
        mPlaceRequested = true;
        return true;
    }

    return false;
}

void SiteBossSwordIronPileRoot::loadParams_() {
    getStaticParam(&mFallWaitCount_s, "FallWaitCount");
    getStaticParam(&mFallSpeed_s, "FallSpeed");
    getStaticParam(&mSlopeRate_s, "SlopeRate");
    getMapUnitParam(&mAddAtkPower_m, "AddAtkPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mActorName_m, "ActorName");
}

}  // namespace uking::ai
