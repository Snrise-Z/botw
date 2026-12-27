#include "Game/Actor/AI/aiInsectRoot.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectInsect.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

InsectRoot::InsectRoot(const InitArg& arg) : CapturedActorRoot(arg) {}

InsectRoot::~InsectRoot() = default;

bool InsectRoot::init_(sead::Heap* heap) {
    return CapturedActorRoot::init_(heap);
}

void InsectRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    CapturedActorRoot::enter_(params);
    mBurnoutTimer.reset(20.0f);
    mFleeSuppressed = false;

    if (auto* controller = mActor->getCharacterController()) {
        sead::Vector3f offset;
        f32 radius;
        if (controller->getFormVertexOffset(&offset, 0))
            controller->getFormRadius(&radius, 0);
    }
}

void InsectRoot::calc_() {
    mActor->getAwarenessSourceHolder()->emitInterest(1, true);

    const auto force_flee = [this] {
        mInvalidTargetTimer.reset(-1.0f);
        mFleeFromPos = mActor->getMtx().getTranslation() - mActor->getMtx().getBase(2);
        changeToFlee();
    };

    if (!uking::act::isMetamorBurnout(mActor)) {
        const auto level =
            ksys::world::Manager::instance()->getIgnitedLevel(mActor->getMtx().getTranslation());
        const auto* insect = mActor->getParam()->getRes().mGParamList->getInsect();
        if (level > (insect ? insect->mFireResistanceLevel.ref() : 0)) {
            if (isCurrentChild("逃走") || isCurrentChild("死亡")) {
                mBurnoutTimer.update();
                if (mBurnoutTimer.value <= sead::Mathf::epsilon())
                    mActor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                                     ksys::act::BaseProc::DeleteReason::Normal);
                return;
            }
            mBurnoutTimer.reset(20.0f);
            force_flee();
            return;
        }
    }

    if (mActor->getInWater() && *mIsEscapeInWater_s) {
        if (!isCurrentChild("逃走") && !isCurrentChild("死亡")) {
            force_flee();
            return;
        }
    } else if (isChangeable() && getCurrentChild()->isFailed()) {
        force_flee();
        return;
    }
    CapturedActorRoot::calc_();
}

// NON_MATCHING: The current and previous target timer values are combined into one wide store.
bool InsectRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != 0x03000009 || mFleeSuppressed || isCurrentChild("死亡"))
        return false;
    if (isCurrentChild("逃走"))
        clearFleeFlagsAndChangeToNormal();
    mFleeSuppressed = true;
    mInvalidTargetTimer.reset(1000000.0f);
    return true;
}

void InsectRoot::changeToDeath() {
    if (isCurrentChild("ロケーターわき出し")) {
        if (auto* controller = mActor->getCharacterController()) {
            const auto up = mActor->getMtx().getBase(1);
            controller->addImpulse(up * controller->getMass() * 7.0f);
        }
    }
    CapturedActorRoot::changeToDeath();
}

bool InsectRoot::shouldFlee() {
    if (mFleeSuppressed)
        return false;
    return CapturedActorRoot::shouldFlee();
}

bool InsectRoot::shouldChangeToDeath() {
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr && damage_mgr->getDamageType() == 0x1c)
        return false;
    return CapturedActorRoot::shouldChangeToDeath();
}

void InsectRoot::leave_() {
    CapturedActorRoot::leave_();
}

void InsectRoot::loadParams_() {
    CapturedActorRoot::loadParams_();
    getStaticParam(&mIsEscapeInWater_s, "IsEscapeInWater");
}

}  // namespace uking::ai
