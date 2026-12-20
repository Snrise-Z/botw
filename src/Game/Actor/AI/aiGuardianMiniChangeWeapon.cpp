#include "Game/Actor/AI/aiGuardianMiniChangeWeapon.h"

#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GuardianMiniChangeWeapon::GuardianMiniChangeWeapon(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original inlines MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
GuardianMiniChangeWeapon::~GuardianMiniChangeWeapon() {
    if (mSender) {
        delete mSender;
        mSender = nullptr;
    }
}

bool GuardianMiniChangeWeapon::init_(sead::Heap* heap) {
    mSender = new (heap) GuardianMiniMessageSender(*mActor);
    return mSender != nullptr;
}

void GuardianMiniChangeWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    // Resolve the actor's damage manager before registering the callback.
    mActor->getDamageMgr();
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
    changeChild("切替開始", nullptr);
}

void GuardianMiniChangeWeapon::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);

    if (!mActor)
        return;

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->applyPartialAnmBoneTargets();
    as_list->applyBasePartialAnmBoneTargets(true);
}

void GuardianMiniChangeWeapon::loadParams_() {
    getStaticParam(&mRotValue_s, "RotValue");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mDamageNodeName_s, "DamageNodeName");
    getStaticParam(&mDamageASName_s, "DamageASName");
}

void GuardianMiniChangeWeapon::calc_() {
    selectChangeWeaponStep();

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("切替開始")) {
            changeToSwitchWeaponChild();
            return;
        }
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("切替終了"))
            setFinished();
    }
}

// NON_MATCHING: pure codegen difference. The two calls to startWeaponChangeAS() are merged into a
// single tail call block that clang places after the reaction type checks instead of before them,
// so the first branch tests "reaction >= 3" rather than "reaction < 3"; the values, calls and
// control flow are identical.
void GuardianMiniChangeWeapon::selectChangeWeaponStep() {
    if (!mActor)
        return;

    auto* mgr = static_cast<uking::act::DamageMgr*>(uking::act::getDamageMgrDerived(mActor));
    if (!mgr)
        return;

    if (mgr->isCounterState() && mgr->getDamageType() != 12) {
        const u32 reaction = mgr->getReactionType();
        if (reaction < 3 || (reaction == 3 && mgr->checkDamageFlags(0)))
            startWeaponChangeAS();
        return;
    }

    if (!mActor)
        return;

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (!as_list->isASFinished(1, 0))
        return;

    if (as_list->getCurrentASName(1, 0) == mDamageASName_s)
        syncSubASWithMain();
}

// NON_MATCHING: pure codegen difference. The payload vector is computed before the spin lock is
// taken in both versions, but the elements are scaled and stored in a different order (the final
// component is computed first) and materialised in different registers; the instruction count and
// all stored values are identical.
void GuardianMiniChangeWeapon::changeToSwitchWeaponChild() {
    const sead::Vector3f dir = sead::Vector3f::ey * *mRotValue_s * sead::Mathf::deg2rad(120.0f);
    const f32 speed = *mRotSpeed_s;

    auto& payload = mSender->mPayload;
    payload.mLock.lock();
    payload.mVec = dir;
    payload.mValue = speed;
    payload.mFlag = false;
    payload.mLock.unlock();

    mSender->sendMessage(*mActor->getMessageTransceiver().getId(), true);
    changeChild("武器切替", nullptr);

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (as_list->getCurrentASName(1, 0) != mDamageASName_s)
        syncSubASWithMain();
}

void GuardianMiniChangeWeapon::changeToSwitchEndChild() {
    changeChild("切替終了", nullptr);

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (as_list->getCurrentASName(1, 0) != mDamageASName_s)
        syncSubASWithMain();
}

void GuardianMiniChangeWeapon::syncSubASWithMain() {
    if (!mActor)
        return;

    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, as_list->getCurrentASName(0, 0).cstr(), 1, 0, true);
    as_list->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setFrame,
                                    as_list->getSequenceValue(0, 0, ksys::as::getSlotFrameRate, 0));
}

// NON_MATCHING: pure codegen difference. The actor and model pointers are reloaded instead of being
// kept in callee-saved registers, which shrinks the stack frame by one saved register, and the
// matrix multiply keeps its intermediate products in a different set of vector registers; every
// call, constant and branch is identical.
void GuardianMiniChangeWeapon::startWeaponChangeAS() {
    ksys::act::Actor* actor = mActor;
    if (!actor)
        return;

    gsys::Model* model = actor->getModel();
    if (!model)
        return;

    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    const gsys::BoneAccessKey root_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mRootNodeName_s.cstr()));
    const gsys::BoneAccessKey damage_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mDamageNodeName_s.cstr()));
    if (!root_key.isValid())
        return;
    if (!damage_key.isValid())
        return;

    as_list->resetPartialBindFlags(1);
    as_list->getSequenceSets()[1].setBindFlag(root_key, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as_list->getSequenceSets()[1].setBindFlag(damage_key, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    as_list->getSequenceSets()[1].applyBindFlags(false);

    as_list->resetPartialBindFlags(0);
    as_list->getSequenceSets()[0].setBindFlag(root_key, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    as_list->getSequenceSets()[0].setBindFlag(damage_key, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as_list->getSequenceSets()[0].applyBindFlags(false);

    if (auto* mgr = uking::act::getDamageMgrDerived(actor)) {
        sead::Vector3f pos;
        if (mgr->getPosition(&pos)) {
            sead::Vector3f dir = pos;
            dir.y = 0.0f;
            dir.x -= actor->getMtx()(0, 3);
            dir.z -= actor->getMtx()(2, 3);
            dir.normalize();

            sead::Matrix33f rot(actor->getMtx());
            rot.transpose();
            dir.mul(rot);

            sead::Vector3f axis;
            f32 angle;
            ksys::util::calcRotationAxisAndAngle(&axis, &angle, dir, sead::Vector3f::ez,
                                                 sead::Vector3f::ey);
            as_list->setObjectValue(9, 0, sead::Mathf::rad2deg(axis.y * angle));
        }
    }

    as_list->startAnimationMaybe(-1.0f, -1.0f, mDamageASName_s.cstr(), 1, 0, true);
}

bool GuardianMiniChangeWeapon::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (!isCurrentChild("切替終了"))
        return false;

    return getCurrentChild()->isFinished();
}

bool GuardianMiniChangeWeapon::isChangeable() const {
    return false;
}

bool GuardianMiniChangeWeapon::handleMessage_(const ksys::Message& message) {
    if (!(mReceiver.receive(message) & 1))
        return false;

    if (!mReceiver.mFlag)
        return false;

    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    // Call resetPayload() through the base class reference so that it dispatches through the
    // receiver's vtable instead of being devirtualised.
    uking::act::MessageReceiverLink& receiver = mReceiver;
    receiver.resetPayload();
    changeToSwitchEndChild();
    return true;
}

void GuardianMiniChangeWeapon::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                    u32* reaction_type, u32* damage_type,
                                                    u64 damage_info) {
    if (*damage_type != static_cast<u32>(-1))
        *damage_type = 1;
}

}  // namespace uking::ai
