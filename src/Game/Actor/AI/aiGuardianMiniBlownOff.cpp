#include "Game/Actor/AI/aiGuardianMiniBlownOff.h"

#include <math/seadMatrix.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GuardianMiniBlownOff::GuardianMiniBlownOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original inlines MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
GuardianMiniBlownOff::~GuardianMiniBlownOff() {
    if (mSender) {
        delete mSender;
        mSender = nullptr;
    }
}

bool GuardianMiniBlownOff::init_(sead::Heap* heap) {
    mSender = new (heap) GuardianMiniMessageSender(*mActor);
    return mSender != nullptr;
}

void GuardianMiniBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    notifyAreaOfBlowOffDir(1.0f);
    changeChild("ふっとび", params);
}

void GuardianMiniBlownOff::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GuardianMiniBlownOff::loadParams_() {
    getStaticParam(&mRotNeckAngle_s, "RotNeckAngle");
    getStaticParam(&mRotNeckSpeed_s, "RotNeckSpeed");
}

bool GuardianMiniBlownOff::handleMessage_(const ksys::Message& message) {
    if (!(mReceiver.receive(message) & 1))
        return false;

    if (!mReceiver.mFlag)
        return false;

    setFinished();
    return true;
}

// NON_MATCHING: pure codegen; the direction matrix multiply keeps its intermediate products in a
// different set of vector registers and the matrix element loads are interleaved differently, as
// is the order of the load of the blow off direction scale. All values, calls and branches are
// identical.
void GuardianMiniBlownOff::notifyAreaOfBlowOffDir(f32 rotNeckSpeedScale) {
    if (!mActor)
        return;

    sead::Vector3f blow_off_dir = sead::Vector3f::ey * *mRotNeckAngle_s;

    if (auto* mgr = uking::act::getDamageMgrDerived(mActor)) {
        sead::Vector3f damage_dir;
        if (mgr->getDamageDir(&damage_dir)) {
            sead::Matrix34f mtx;
            if (mgr->getAttackSourceMtx(&mtx)) {
                // The blow off direction only depends on the horizontal damage direction.
                damage_dir.y = 0;
                damage_dir.normalize();

                // Convert the damage direction from world space to the attacker's local space.
                sead::Matrix33f rot(mtx);
                rot.transpose();
                damage_dir.mul(rot);

                sead::Vector3f axis;
                f32 angle;
                ksys::util::calcRotationAxisAndAngle(&axis, &angle, damage_dir, sead::Vector3f::ez,
                                                     sead::Vector3f::ey);
                if (axis.y < 0)
                    blow_off_dir.negate();
            }
        }
    }

    const f32 speed = *mRotNeckSpeed_s * rotNeckSpeedScale;

    auto& payload = mSender->mPayload;
    payload.mLock.lock();
    payload.mVec = blow_off_dir;
    payload.mValue = speed;
    payload.mFlag = false;
    payload.mLock.unlock();

    mSender->sendMessage(*mActor->getMessageTransceiver().getId(), true);
}

}  // namespace uking::ai
