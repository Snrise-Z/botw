#include "Game/Actor/AI/aiChildDeviceReflectArrow.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Action/actionBowChildArrowRain.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Sent by BowChildArrowRain when one of its arrow rain children is launched or reflected.
// The payload is a BowChildArrowRain::ChildArrowShotInfo.
static constexpr u32 cChildArrowShotMessageType = 0x08000056;
// Sent by SiteBossArrowRainAttack to every child device to set its reflect count.
// The payload is a SiteBossChildActors::ChildDevicePayload.
static constexpr u32 cSetReflectCountMessageType = 0x08000054;

// If the target is closer than this distance, the arrow is shot with this speed instead.
static constexpr f32 cCloseTargetSpeed = 0.2f;
// The minimum speed the arrow is shot with when it is aimed at the target.
static constexpr f32 cMinShotSpeed = 0.8f;
// The speed scale used when the arrow is sent back to its launcher and when it aims at the target.
static constexpr f32 cReturnToLauncherSpeedScale = 0.3f;
static constexpr f32 cAimAtTargetSpeedScale = 1.2f;

ChildDeviceReflectArrow::ChildDeviceReflectArrow(const InitArg& arg) : WithoutWeaponArrow(arg) {}

ChildDeviceReflectArrow::~ChildDeviceReflectArrow() {
    if (auto* physics = getActor()->getPhysics())
        physics->removeSystemGroupHandlers();
}

void ChildDeviceReflectArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    WithoutWeaponArrow::enter_(params);

    mTimer.reset(0.0f);
    mReflectRequested = false;
    mIsReflectPending = false;
    mIsShootingAtTarget = false;
    mSpeed = 0.0f;
    mSpeedScale = 0.0f;
    mReflectCount = 0;
}

void ChildDeviceReflectArrow::loadParams_() {
    WithoutWeaponArrow::loadParams_();
    getStaticParam(&mReflectCountMax_s, "ReflectCountMax");
    getStaticParam(&mReflectAimSpeed_s, "ReflectAimSpeed");
    getStaticParam(&mReflectAccel_s, "ReflectAccel");
}

// NON_MATCHING: pure codegen difference. The original sets up a register before the call to
// ksys::util::makeMtxFromForwardAndUp() that the callee never reads; the calls, the values
// computed and the values stored are identical.
void ChildDeviceReflectArrow::calc_() {
    WithoutWeaponArrow::calc_();

    mTimer.update();

    if (!isReflectRequested()) {
        getCurrentChild()->setDynamicParam(false, "IsReInitShoot");
        return;
    }

    mSpeed = mActor->getVelocity().length();

    sead::Vector3f dir = mTargetPos;
    dir -= mPos;
    const f32 dist = dir.normalize();

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, dir, sead::Vector3f::ey, mPos);
    if (auto* body = mActor->getMainBody())
        body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});

    setReflectRequested(false);

    f32 speed = cCloseTargetSpeed;
    if (dist > speed)
        speed = sead::Mathf::max(mSpeed * mSpeedScale, cMinShotSpeed);
    dir *= speed;

    if ((getReflectCount() & 3) == 0) {
        shoot(dir, false, "発射");
    } else {
        getCurrentChild()->setDynamicParam(dir, "FirstSpeed");
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");
        getCurrentChild()->setDynamicParam(true, "IsReInitShoot");
    }

    mIsReflectPending = false;
}

bool ChildDeviceReflectArrow::checkAttackInfoHits(bool* hit_child_device, bool*) {
    if (!uking::act::hasAttackInfo(mActor))
        return false;

    const s32 num = uking::act::getNumAttackInfo(mActor);
    bool result = true;
    for (s32 i = 0; i < num; ++i) {
        uking::act::AttackInfo* info = uking::act::getAttackInfo(mActor, i);
        if (!info)
            continue;

        if (!info->mProcLink.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->mProcLink, &accessor);
        if (accessor.getName() == "Enemy_SiteBoss_Bow_ChildDevice") {
            *hit_child_device = true;
            result = false;
        }
    }
    return result;
}

void ChildDeviceReflectArrow::onHit() {
    WithoutWeaponArrow::onHit();
}

// NON_MATCHING: pure codegen difference. The compiler lowered the choice between the two
// parameter pointers with the inverted condition and the two addresses swapped; the pointer that
// is chosen for each value of the flag is the same.
f32 ChildDeviceReflectArrow::getAccel() {
    return mIsShootingAtTarget ? *mAccel_s : *mReflectAccel_s;
}

// NON_MATCHING: pure codegen difference. The compiler lowered the choice between the two
// parameter pointers with the inverted condition and the two addresses swapped; the pointer that
// is chosen for each value of the flag is the same.
f32 ChildDeviceReflectArrow::getAimSpeed() {
    return mIsShootingAtTarget ? *mAimSpeed_s : *mReflectAimSpeed_s;
}

s32 ChildDeviceReflectArrow::getStickTime() {
    return mIsShootingAtTarget ? WithoutWeaponArrow::getStickTime() : 0;
}

bool ChildDeviceReflectArrow::isInShootState() {
    if (WithoutWeaponArrow::isInShootState())
        return true;
    return isCurrentChild("反射");
}

bool ChildDeviceReflectArrow::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value == cChildArrowShotMessageType) {
        if (msg->getUserData()) {
            if (hasReflected() || mIsReflectPending)
                return true;

            auto* info = static_cast<uking::action::BowChildArrowRain::ChildArrowShotInfo*>(
                msg->getUserData());
            setReflectRequested(true);
            mPos = info->mChildPos;

            if (info->mIsChildAlive && *mReflectCountMax_s > getReflectCount()) {
                setTargetPos(info->mLaunchPos);
                ++mReflectCount;
                mSpeedScale = cReturnToLauncherSpeedScale;
                mIsShootingAtTarget = false;
            } else {
                setTargetPos(info->mTargetPos);
                mSpeedScale = cAimAtTargetSpeedScale;
                mIsShootingAtTarget = true;
            }
            return true;
        }
    }

    if (msg->getType().value == cSetReflectCountMessageType) {
        if (!msg->getUserData())
            return false;

        auto* payload = static_cast<SiteBossChildActors::ChildDevicePayload*>(msg->getUserData());
        // The payload carries the index of the child device; the child devices therefore start
        // with the same reflect count in groups of four.
        mReflectCount = ~(payload->mCount & 3) + *mReflectCountMax_s;
        return true;
    }

    return false;
}

bool ChildDeviceReflectArrow::isReflectRequested() {
    return mReflectRequested;
}

void ChildDeviceReflectArrow::setReflectRequested(bool requested) {
    mReflectRequested = requested;
}

s32 ChildDeviceReflectArrow::getReflectCount() {
    return mReflectCount;
}

sead::Vector3f* ChildDeviceReflectArrow::getTargetPos() {
    return &mTargetPos;
}

void ChildDeviceReflectArrow::setTargetPos(const sead::Vector3f& pos) {
    mTargetPos = pos;
}

}  // namespace uking::ai
