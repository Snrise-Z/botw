#include "Game/Actor/Action/actionSiteBossSwordAfterImageMove.h"

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

SiteBossSwordAfterImageMove::SiteBossSwordAfterImageMove(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossSwordAfterImageMove::~SiteBossSwordAfterImageMove() {
    if (auto* unit = static_cast<SiteBossSwordAfterImageUnit**>(mSiteBossSwordAfterImageUnit_a)) {
        if (*unit == &mUnit)
            *unit = nullptr;
    }
}

bool SiteBossSwordAfterImageMove::init_(sead::Heap* heap) {
    *static_cast<SiteBossSwordAfterImageUnit**>(mSiteBossSwordAfterImageUnit_a) = &mUnit;
    return true;
}

void SiteBossSwordAfterImageMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsMoving = false;
    mIsFlagSet = true;
    mIsShieldRepair = false;

    if (*mPatternID_m == 0 || *mPatternID_m == 1 || *mPatternID_m == 5 || *mPatternID_m == 6) {
        setFinished();
        return;
    }
    if (*mPatternID_m == 10) {
        setFinished();
        return;
    }

    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->getXLink()->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::EffectVisible);

    mTimer.reset(*mMoveFrame_s, -1.0f);
    getActor()->getMtx().getTranslation(mStartPos);
}

void SiteBossSwordAfterImageMove::leave_() {
    if (mIsFlagSet)
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
}

void SiteBossSwordAfterImageMove::loadParams_() {
    getStaticParam(&mMoveFrame_s, "MoveFrame");
    getMapUnitParam(&mPatternID_m, "PatternID");
    getAITreeVariable(&mSiteBossSwordAfterImageUnit_a, "SiteBossSwordAfterImageUnit");
}

// NON_MATCHING: the original keeps the local position vector in registers and only stores it when
// passing it to changePosition; here clang keeps it on the stack for the whole function, which
// changes the register allocation and instruction scheduling of the movement math. The computed
// position and all arithmetic are identical.
void SiteBossSwordAfterImageMove::calc_() {
    if (!mIsMoving)
        return;

    if (mPlayShieldAS) {
        mPlayShieldAS = false;
        if (mIsShieldRepair)
            playAS("Shield_Repair", false, 0, 0, -1.0f);
        else
            playAS("Shield_Break", false, 0, 0, -1.0f);
    }

    sead::Vector3f pos = mTargetPos;
    if (mTimer.value > 1.0f) {
        sead::Vector3f dir = mTargetPos - mStartPos;
        const f32 dist = dir.normalize();
        const f32 ratio = (*mMoveFrame_s - mTimer.value) / *mMoveFrame_s;
        pos = mStartPos + dir * (dist * ratio);
    }

    if (auto* body = getActor()->getMainBody())
        body->changePosition(pos, ksys::phys::KeepAngularVelocity{true});

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

bool SiteBossSwordAfterImageMove::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check. Reading the pointer through an empty
    // asm block defeats that assumption.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value != cMoveMessageType)
        return false;

    if (!msg->getUserData())
        return false;

    auto* payload = static_cast<Payload*>(msg->getUserData());
    if (!payload)
        return false;

    mTargetPos = payload->mPos;
    mTimer.reset(5.0f, -1.0f);
    mIsMoving = true;
    mPlayShieldAS = true;
    mIsFlagSet = payload->mIsFlagSet;
    mIsShieldRepair = payload->mIsShieldRepair;
    mUnit.mIsElecSword = payload->mIsElecSword;
    mUnit.mIsElecShield = payload->mIsElecShield;
    return true;
}

}  // namespace uking::action
