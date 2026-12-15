#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SiteBossBowChildDeviceRoot::SiteBossBowChildDeviceRoot(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

SiteBossBowChildDeviceRoot::~SiteBossBowChildDeviceRoot() = default;

bool SiteBossBowChildDeviceRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossBowChildDeviceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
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
        if (mIsIgnoreHightOffset) {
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
                if (mIsIgnoreHightOffset) {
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
                if (mIsIgnoreHightOffset) {
                    move_target_pos = mTargetPos;
                } else if (mTargetLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mTargetLink, &accessor);
                    move_target_pos = accessor.getActorMtx().getTranslation();
                } else {
                    move_target_pos = getActor()->getMtx().getTranslation();
                }
                pack.addVec3(move_target_pos, "MoveTargetPos", -1);

                pack.addBool(mIsIgnoreHightOffset, "IsIgnoreHightOffset", -1);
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

}  // namespace uking::ai
