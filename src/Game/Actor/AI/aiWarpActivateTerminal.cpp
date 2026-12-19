#include "Game/Actor/AI/aiWarpActivateTerminal.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/uiDungeonMapState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WarpActivateTerminal::WarpActivateTerminal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WarpActivateTerminal::~WarpActivateTerminal() = default;

bool WarpActivateTerminal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WarpActivateTerminal::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getActor()->isWaitRevivalForUsed()) {
        ksys::act::disableAllAttClients(getActor());

        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        // The original routes this call through the vtable, so call it through a pointer.
        (&mAttentionBinder)->resetPayload();

        changeChild("起動後待機");
    } else {
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();

        changeChild("待機");
    }

    mIsBootRequested = false;
}

// NON_MATCHING: codegen only. The original keeps the home matrix translation in callee-saved
// registers across the getHomePos call and therefore saves two more registers, while this build
// stores the values into the floor entry info immediately; the loads/stores are scheduled
// differently as a result. The logic and control flow are identical.
void WarpActivateTerminal::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();

    // Let the dungeon map know where this terminal is so it can be shown as a warp point.
    {
        ui::DungeonMapState::FloorEntryInfo info;
        info.mType = *mRemainsTerminalType_m;
        info.mHomePos = actor->getHomeMtx().getTranslation();
        sead::Vector3f home_pos;
        actor->getHomePos(&home_pos);
        info.mTransformedPos = home_pos;
        info.mIsWaitRevival = actor->isWaitRevivalForUsed();
        info.mActor = actor;
        ui::registerDungeonMapFloorEntry(info);
    }

    if (!child->isChangeable() && !child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("待機")) {
        if (*mIsCheckLimit_s) {
            const sead::Vector3f up = sead::Vector3f::ey;
            sead::Matrix34f mtx;
            actor->getHomeMtx(&mtx);
            const f32 angle = sead::Mathf::acos(up.dot(mtx.getBase(1)));
            if (angle >= *mDoLimitAngle_s)
                ksys::act::disableAllAttClients(actor);
            else
                ksys::act::enableAllAttClients(actor);
        } else {
            ksys::act::enableAllAttClients(actor);
        }

        if (mAttentionBinder.mReceived || mIsBootRequested) {
            mIsBootRequested = false;
            ksys::act::disableAllAttClients(actor);

            mAttentionBinder.mReceived = false;
            mAttentionBinder.mLink.reset();
            // The original routes this call through the vtable, so call it through a pointer.
            (&mAttentionBinder)->resetPayload();

            changeChild("起動");
            return;
        }
    }

    if (isCurrentChild("起動")) {
        const bool is_able_to_reboot = *mIsAbleToReboot_s;
        const bool wait_revival = actor->isWaitRevivalForUsed();

        if (is_able_to_reboot) {
            if (wait_revival) {
                ksys::act::disableAllAttClients(actor);

                mAttentionBinder.mReceived = false;
                mAttentionBinder.mLink.reset();
                (&mAttentionBinder)->resetPayload();

                changeChild("起動後待機");
                return;
            }

            ksys::act::enableAllAttClients(actor);

            mAttentionBinder.mReceived = false;
            mAttentionBinder.mLink.reset();
            (&mAttentionBinder)->resetPayload();

            changeChild("再起動準備");
            return;
        }

        if (wait_revival) {
            ksys::act::disableAllAttClients(actor);

            mAttentionBinder.mReceived = false;
            mAttentionBinder.mLink.reset();
            (&mAttentionBinder)->resetPayload();

            changeChild("起動後待機");
            return;
        }
    }

    if (isCurrentChild("再起動準備")) {
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();

        changeChild("待機");
    }
}

// NON_MATCHING: codegen only. The compiler tail-merges the SafeString construction and
// getBoolByKey call of the three region checks into one shared block, while the original keeps a
// separate block per region. The calls, arguments and results are identical.
bool WarpActivateTerminal::isBlockedByRemainsRotation() {
    if (!*mIsRejectMsgForRemains_s)
        return false;

    auto* actor = getActor();
    if (!actor->hasForbidAttentionLink_0())
        return false;
    if (actor->checkForbidAttentionSignal())
        return true;

    bool blocked = false;
    if (!StageInfo::isRemainsElectric())
        blocked = ksys::gdt::getBoolByKey("RemainsElectric_Drum2Rotate0", false);
    else if (!StageInfo::isRemainsFire())
        blocked = ksys::gdt::getBoolByKey("RemainsFire_Rotate0", false);
    else if (!StageInfo::isRemainsWind())
        blocked = ksys::gdt::getBoolByKey("RemainsWind_RotHorizontal", false);
    return blocked;
}

// NON_MATCHING: codegen only. The boolean returned by receiveAnyPlayerAttentionMessageMaybe is
// canonicalised in the shared epilogue instead of at the call site, so only the function tail
// differs.
bool WarpActivateTerminal::handleMessage_(const ksys::Message& message) {
    if (*mIsRejectMsgForRemains_s && isBlockedByRemainsRotation())
        return true;

    if (*mIsCheckLimit_s) {
        const sead::Vector3f up = sead::Vector3f::ey;
        sead::Matrix34f mtx;
        getActor()->getHomeMtx(&mtx);
        const f32 angle = sead::Mathf::acos(up.dot(mtx.getBase(1)));
        if (angle >= *mDoLimitAngle_s)
            return false;
    }

    if (mAttentionBinder.receiveAnyPlayerAttentionMessageMaybe(message))
        return true;
    return false;
}

void WarpActivateTerminal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WarpActivateTerminal::loadParams_() {
    getStaticParam(&mDoLimitAngle_s, "DoLimitAngle");
    getStaticParam(&mIsAbleToReboot_s, "IsAbleToReboot");
    getStaticParam(&mIsCheckLimit_s, "IsCheckLimit");
    getStaticParam(&mIsRejectMsgForRemains_s, "IsRejectMsgForRemains");
    getMapUnitParam(&mRemainsTerminalType_m, "RemainsTerminalType");
    getMapUnitParam(&mRemainsTerminalIndex_m, "RemainsTerminalIndex");
}

}  // namespace uking::ai
