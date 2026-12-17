#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message types sent by the site boss to its bow's child devices.
// The weak point messages carry no payload.
static constexpr u32 cDisableWeakPointMessageType = 0x0800002f;
static constexpr u32 cEnableWeakPointMessageType = 0x08000030;
// The following messages set one of the child device states (see mState) and carry a Payload.
static constexpr u32 cCreateMessageType = 0x0800004d;
static constexpr u32 cAppearMessageType = 0x0800004e;
static constexpr u32 cNormalWaitMessageType = 0x0800004f;
static constexpr u32 cGaleArrowMessageType = 0x08000050;
static constexpr u32 cSkyArrowMessageType = 0x08000053;
static constexpr u32 cReflectArrowMessageType = 0x08000055;
// Sent to the root AI that manages the bow's child devices when one of them broke or disappeared.
// The payload is the child's ID (mCount).
static constexpr u32 cDestroyedMessageType = 0x08000057;
// Sent to actors that are no longer being operated; the site boss AIs acknowledge it.
static constexpr u32 cSleepMessageType = 0x03000007;

SiteBossBowChildDeviceRoot::SiteBossBowChildDeviceRoot(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

SiteBossBowChildDeviceRoot::~SiteBossBowChildDeviceRoot() {
    if (auto* physics = getActor()->getPhysics())
        physics->removeSystemGroupHandlers();
}

bool SiteBossBowChildDeviceRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The tail of the function schedules the address
// computation for the parent link assignment after the epilogue and picks different registers for
// the timer constants; the stored values and the call order are identical.
void SiteBossBowChildDeviceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = getActor()->getMainBody()) {
        body->setContactAll();
        body->setGravityFactor(0.0f);
    }
    if (auto* body = getActor()->getTgtBody())
        body->setContactAll();

    changeAS("Wait_Battle", true, 1, 0);
    changeChild("生成待機", nullptr);

    mState = 7;
    mPrevState = 7;
    mIsWeakPointDisabled = false;

    getActor()->xlinkEventOn(0x19, false, false);

    if (auto* chemical = getActor()->getChemicalStuff()) {
        chemical->reset();
        chemical->setDisabled(true);
    }

    mCount = *mCount_m;
    mTimer.reset(300.0f);
    mXRotateAngle = *mXRotateSpeed_s;
    mParentActor = getActor()->getCreateArgBaseProcLink();
}

void SiteBossBowChildDeviceRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossBowChildDeviceRoot::loadParams_() {
    getStaticParam(&mXRotateSpeed_s, "XRotateSpeed");
    getStaticParam(&mSlowRate_s, "SlowRate");
    getMapUnitParam(&mCount_m, "Count");
}

// NON_MATCHING: pure codegen difference. The compiler assigns different stack slots to the
// SafeString/Vector3f temporaries, emits the mState 6/5/4 bodies in a different order and merges
// the Vector3f stores (this build is 926 instructions vs the original's 940); the control flow, the
// child changes and the values passed to the children are identical.
void SiteBossBowChildDeviceRoot::calc_() {
    updateDamageAndWaitAS();

    if (isDamageFromPlayerOrArrow(this) && !isCurrentChild("破壊")) {
        changeToDestroyChild();
        return;
    }

    if (isCurrentChild("破壊") || isCurrentChild("自然消滅"))
        return;

    const f32 rotate_speed = *mXRotateSpeed_s;
    mXRotateAngle = rotate_speed;
    f32 rotate_angle = rotate_speed * ksys::VFR::instance()->getDeltaFrame();
    if (uking::act::isSlowTimeMaybe())
        rotate_angle *= *mSlowRate_s;

    if (isCurrentChild("通常待機") && getCurrentChild()->isFailed()) {
        changeToDestroyChild();
        return;
    }

    if (isCurrentChild("通常待機") || isCurrentChild("疾風弾") || isCurrentChild("天空弾") ||
        isCurrentChild("反射弾")) {
        if (auto* body = getActor()->getMainBody())
            body->setNoCollisionResponse();

        sead::Vector3f target_pos;
        if (mTargetLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mTargetLink, &accessor);
            target_pos = accessor.getActorMtx().getTranslation();
        } else {
            target_pos = getActor()->getMtx().getTranslation();
        }
        getCurrentChild()->setDynamicParam(target_pos, "TargetPos");

        sead::Vector3f move_target_pos;
        if (mIsIgnoreHeightOffset) {
            move_target_pos = mTargetPos;
        } else if (mTargetLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mTargetLink, &accessor);
            move_target_pos = accessor.getActorMtx().getTranslation();
        } else {
            move_target_pos = getActor()->getMtx().getTranslation();
        }
        getCurrentChild()->setDynamicParam(move_target_pos, "MoveTargetPos");
        getCurrentChild()->setDynamicParam(rotate_angle, "XRotateAngle");
    }

    if (isCurrentChild("出現")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (mCount != -1) {
                if (mPrevState == 7) {
                    mState = 3;
                } else {
                    mState = mPrevState;
                    mPrevState = 7;
                }
            }
        }
    }

    if (isCurrentChild("生成待機") && mState == 1) {
        mState = 7;
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(mCount, "ID", -1);
        mParentActor.hasProc();  // result unused in the original
        pack.addActor(mParentActor, "ParentActor", -1);
        changeChild("生成", &pack);
    } else if (isCurrentChild("生成待機") && (getActor()->getAiInhibitor() != nullptr ||
                                              (getActor()->getMapObject() != nullptr &&
                                               getActor()->getMapObject()->getFlags0().isOn(
                                                   ksys::map::Object::Flag0::IsRegistered)))) {
        ksys::act::ai::InlineParamPack pack;
        pack.addInt(mCount, "ID", -1);
        mParentActor.hasProc();  // result unused in the original
        pack.addActor(mParentActor, "ParentActor", -1);
        changeChild("生成", &pack);
    } else if (isCurrentChild("生成") && mState == 2) {
        mState = 7;
        changeChild("出現", nullptr);
    } else {
        // The state machine is skipped when the appear child has ended with no remaining count;
        // the original branches straight to the shared tail in that case.
        bool stopped = false;
        if (isCurrentChild("出現")) {
            auto* child = getCurrentChild();
            if ((child->isFinished() || child->isFailed()) && mCount == -1) {
                if (auto* body = getActor()->getMainBody())
                    body->setLinearVelocity(sead::Vector3f::zero);
                stopped = true;
            }
        }

        if (!stopped) {
            if (mState == 6) {
                mState = 7;
                ksys::act::ai::InlineParamPack pack;
                pack.addInt(mCount, "ID", -1);

                sead::Vector3f target_pos;
                if (mTargetLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mTargetLink, &accessor);
                    target_pos = accessor.getActorMtx().getTranslation();
                } else {
                    target_pos = getActor()->getMtx().getTranslation();
                }
                pack.addVec3(target_pos, "TargetPos", -1);

                sead::Vector3f move_target_pos;
                if (mIsIgnoreHeightOffset) {
                    move_target_pos = mTargetPos;
                } else if (mTargetLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mTargetLink, &accessor);
                    move_target_pos = accessor.getActorMtx().getTranslation();
                } else {
                    move_target_pos = getActor()->getMtx().getTranslation();
                }
                pack.addVec3(move_target_pos, "MoveTargetPos", -1);

                mParentActor.hasProc();  // result unused in the original
                pack.addActor(mParentActor, "ParentActor", -1);
                pack.addBool(mIsReflectAmongChild, "IsReflectAmongChild", -1);
                pack.addFloat(rotate_angle, "XRotateAngle", -1);
                changeChild("反射弾", &pack);
            } else if (mState == 5) {
                mState = 7;
                ksys::act::ai::InlineParamPack pack;
                pack.addInt(mCount, "ID", -1);

                sead::Vector3f target_pos;
                if (mTargetLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mTargetLink, &accessor);
                    target_pos = accessor.getActorMtx().getTranslation();
                } else {
                    target_pos = getActor()->getMtx().getTranslation();
                }
                pack.addVec3(target_pos, "TargetPos", -1);

                sead::Vector3f move_target_pos;
                if (mIsIgnoreHeightOffset) {
                    move_target_pos = mTargetPos;
                } else if (mTargetLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mTargetLink, &accessor);
                    move_target_pos = accessor.getActorMtx().getTranslation();
                } else {
                    move_target_pos = getActor()->getMtx().getTranslation();
                }
                pack.addVec3(move_target_pos, "MoveTargetPos", -1);

                pack.addBool(mIsIgnoreHeightOffset, "IsIgnoreHightOffset", -1);
                mParentActor.hasProc();  // result unused in the original
                pack.addActor(mParentActor, "ParentActor", -1);
                pack.addFloat(rotate_angle, "XRotateAngle", -1);
                changeChild("天空弾", &pack);
            } else if (mState == 4) {
                mState = 7;
                ksys::act::ai::InlineParamPack pack;
                pack.addInt(mCount, "ID", -1);
                mParentActor.hasProc();  // result unused in the original
                pack.addActor(mParentActor, "ParentActor", -1);
                pack.addFloat(rotate_angle, "XRotateAngle", -1);
                changeChild("疾風弾", &pack);
            } else if (isCurrentChild("天空弾")) {
                auto* child = getCurrentChild();
                if (child->isFinished() || child->isFailed()) {
                    changeToNormalWaitChild();
                } else if (getCurrentChild()->isChangeable() && mState == 3) {
                    changeToNormalWaitChild();
                }
            } else if (isCurrentChild("疾風弾")) {
                auto* child = getCurrentChild();
                if (child->isFinished() || child->isFailed() || mState == 3)
                    changeToNormalWaitChild();
            } else if (mState == 3) {
                changeToNormalWaitChild();
            }
        }
    }

    if (isCurrentChild("破壊") || isCurrentChild("自然消滅"))
        return;

    if (mCount == -1) {
        mTimer.update();
        if (mTimer.value > sead::Mathf::epsilon())
            return;
        changeToNaturalDisappearChild();
        return;
    }

    if (mParentActor.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mParentActor, &accessor);
        if (!accessor.hasProc())
            return;
        const s32 life = accessor.actorGetLife();
        if (life != 0)
            return;
    }

    if (isCurrentChild("生成待機") || isCurrentChild("出現") || isCurrentChild("生成")) {
        getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        return;
    }

    changeToNaturalDisappearChild();
}

void SiteBossBowChildDeviceRoot::updateDamageAndWaitAS() {
    if (!mParentActor.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mParentActor, &accessor);
    if (!accessor.hasProc())
        return;

    if (uking::act::siteBossHasDamage(accessor)) {
        changeAS("Damage_Material", false, 1, 0);
        return;
    }

    if (auto* as_list = getActor()->getASList()) {
        if (as_list->getCurrentASName(1, 0) == "Down_Wait") {
            if (!uking::act::siteBossIsDown(accessor))
                changeAS("Wait_Battle", false, 1, 0);
        } else if (as_list->getCurrentASName(1, 0) == "Wait_Battle") {
            if (uking::act::siteBossIsDown(accessor))
                changeAS("Down_Wait", false, 1, 0);
        }
    }

    if (checkAS(1, 0)) {
        // The original queries the site boss state once per branch instead of keeping it.
        if (uking::act::siteBossIsDown(accessor))
            changeAS("Down_Wait", false, 1, 0);
        else if (!uking::act::siteBossIsDown(accessor))
            changeAS("Wait_Battle", false, 1, 0);
    }
}

// NON_MATCHING: pure codegen difference. The temporary holding the message type is placed in the
// upper half of the free stack slot instead of the lower half; everything else is identical.
void SiteBossBowChildDeviceRoot::changeToDestroyChild() {
    if (mParentActor.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mParentActor, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                 ksys::MessageType(cDestroyedMessageType), &mCount, true);
    }

    if (auto* body = mActor->getMainBody())
        body->resetNoCollisionResponse();

    changeChild("破壊", nullptr);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the stack slots of the parameter
// pack, of the target position and of the accessor in a different order, copies the target
// position as a pair of words followed by a single word instead of three single words, and uses
// different registers; the operations performed are otherwise identical.
void SiteBossBowChildDeviceRoot::changeToNormalWaitChild() {
    mState = 7;

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f target_pos;
    if (mTargetLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mTargetLink, &accessor);
        target_pos = accessor.getActorMtx().getTranslation();
    } else {
        target_pos = getActor()->getMtx().getTranslation();
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addInt(mCount, "ID", -1);
    mParentActor.hasProc();  // result unused in the original
    pack.addActor(mParentActor, "ParentActor", -1);
    pack.addFloat(mXRotateAngle, "XRotateAngle", -1);

    changeChild("通常待機", &pack);
}

// NON_MATCHING: pure codegen difference. The temporary holding the message type is placed in the
// upper half of the free stack slot instead of the lower half; everything else is identical.
void SiteBossBowChildDeviceRoot::changeToNaturalDisappearChild() {
    if (mParentActor.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mParentActor, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                 ksys::MessageType(cDestroyedMessageType), &mCount, true);
    }

    if (auto* body = mActor->getMainBody())
        body->resetNoCollisionResponse();

    changeChild("自然消滅", nullptr);
}

// NON_MATCHING: pure codegen difference. The final check for the sleep message is compiled into a
// comparison whose result is returned directly instead of a branch to the shared rejection path;
// the rest of the function is identical.
bool SiteBossBowChildDeviceRoot::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value == cDisableWeakPointMessageType) {
        if (!mIsWeakPointDisabled) {
            if (auto* physics = getActor()->getPhysics()) {
                auto* handler = physics->getAssignedSystemGroupHandler(0);
                if (auto* body = getActor()->getMainBody())
                    body->setContactLayerAndHandler(ksys::phys::ContactLayer::EntityNoHit, handler);
                handler = physics->getAssignedSystemGroupHandler(1);
                if (auto* body = getActor()->getTgtBody())
                    body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorNoHit, handler);
            }
            mIsWeakPointDisabled = true;
        }
        return true;
    }

    if (msg->getType().value == cEnableWeakPointMessageType) {
        auto* physics = getActor()->getPhysics();
        if (!physics)
            return true;

        auto* handler = physics->getAssignedSystemGroupHandler(0);
        if (auto* body = getActor()->getMainBody())
            body->setContactLayerAndHandler(ksys::phys::ContactLayer::EntitySmallObject, handler);
        handler = physics->getAssignedSystemGroupHandler(1);
        if (auto* body = getActor()->getTgtBody()) {
            if (!isCurrentChild("生成待機"))
                body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorEnemy, handler);
        }
        mIsWeakPointDisabled = false;
        return true;
    }

    // The message type is queried again for every comparison because the original re-evaluates
    // the (virtual) getter each time.
    if (msg->getUserData()) {
        if (msg->getType().value == cCreateMessageType ||
            msg->getType().value == cAppearMessageType ||
            msg->getType().value == cNormalWaitMessageType ||
            msg->getType().value == cGaleArrowMessageType ||
            msg->getType().value == cSkyArrowMessageType ||
            msg->getType().value == cReflectArrowMessageType) {
            auto* payload = static_cast<Payload*>(msg->getUserData());

            if (payload->mParentProc)
                mParentActor.acquire(payload->mParentProc, false);
            if (payload->mTargetLink)
                mTargetLink = *payload->mTargetLink;

            mIsIgnoreHeightOffset = false;
            mCount = payload->mCount;

            if (msg->getType().value == cCreateMessageType) {
                if (mState != 7)
                    mPrevState = mState;
                mState = 1;
                return true;
            }
            if (msg->getType().value == cAppearMessageType) {
                if (mState != 7)
                    mPrevState = mState;
                mState = 2;
                return true;
            }
            if (msg->getType().value == cNormalWaitMessageType) {
                mState = 3;
                return true;
            }
            if (msg->getType().value == cGaleArrowMessageType) {
                mState = 4;
                return true;
            }
            if (msg->getType().value == cSkyArrowMessageType) {
                mIsIgnoreHeightOffset = (payload->mFlags >> 1) & 1;
                mTargetPos = payload->mTargetPos;
                mState = 5;
                return true;
            }
            if (msg->getType().value == cReflectArrowMessageType) {
                mIsReflectAmongChild = payload->mFlags & 1;
                mIsIgnoreHeightOffset = (payload->mFlags >> 1) & 1;
                mTargetPos = payload->mTargetPos;
                mState = 6;
                return true;
            }
        }
    }

    if (msg->getType().value == cSleepMessageType)
        return true;
    return false;
}

}  // namespace uking::ai
