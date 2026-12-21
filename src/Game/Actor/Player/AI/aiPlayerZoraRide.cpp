#include "Game/Actor/Player/AI/aiPlayerZoraRide.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/RuneMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

// Do-command that is shown while the player is riding the Zora and may not change equipment.
constexpr s32 cZoraRideDoCommand = 0x45;

PlayerZoraRide::PlayerZoraRide(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PlayerZoraRide::~PlayerZoraRide() = default;

bool PlayerZoraRide::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    static_cast<act::Player*>(mActor)->clearMoveStateFlagsMaybe();

    mIsModelBound = false;
    mWaitingForCalcParent = true;

    // Make the actor the attention system is targeting (the Zora the player is riding) the
    // player's connected calc parent.
    if (!mActor->getConnectedCalcParent()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::Attention::instance()->getAttentionTargetActor(&accessor))
            accessor.setThisActorAsParent(mActor, false);
    }

    static_cast<act::Player*>(mActor)->removeHeadBodyFromWorld();

    if (!handlePendingChildChange())
        changeChild("乗り");
}

// NON_MATCHING: codegen only. When the identity matrix is copied into the bind info, the original
// redundantly clears the unused fourth column of each row while our build copies the rows
// unchanged, and the stores of the other bind info fields are scheduled around that copy in a
// different order. The values stored, the calls and the control flow are identical.
void PlayerZoraRide::calc_() {
    if (!mIsModelBound) {
        auto* parent = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
        if (parent) {
            mModelBindInfo.getLink().acquire(parent, false);
            ksys::act::ActorBind& bind = mModelBindInfo;
            bind.resetKey(&bind.getLink());
            mModelBindInfo.mBoneName = "Saddle";
            mModelBindInfo.mBindType = 0;
            mModelBindInfo.mKey.getKey().reset();
            mModelBindInfo.mMtx = sead::Matrix34f::ident;
            mActor->setModelBindInfo(&mModelBindInfo);
            mIsModelBound = true;
        }
    }

    if (handlePendingChildChange())
        return;

    // The original evaluates this and ignores the result.
    getCurrentChild()->isChangeable();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("マグネ")) {
            changeChild("乗り");
            return;
        }
    }

    if (!(static_cast<act::Player*>(mActor)->mPlayerFlags2 & 0x100) ||
        mActor->getASList()->invokeSequenceCallback(2, nullptr, 1, 1,
                                                    &ksys::as::getASEventForFourthSlot, 0, true)) {
        if (updateEquipmentChange())
            return;
    }

    if (auto* rune_mgr = RuneMgr::instance()) {
        if (static_cast<act::Player*>(mActor)->mEquipmentTypeName ==
                static_cast<act::Player*>(mActor)->getEquipmentTypeName(6) &&
            uking::isPlayerActionButtonTrig(static_cast<act::Player*>(mActor)->mController, 0x22)) {
            rune_mgr->requestPutAway();
            if (rune_mgr->isSelectedRune(2))
                static_cast<act::Player*>(mActor)->setNewEquipmentTypeName(5);
            else
                static_cast<act::Player*>(mActor)->itemCommonStartMaybe();
        }
    }

    if (static_cast<act::Player*>(mActor)->mEquipmentTypeName ==
            static_cast<act::Player*>(mActor)->getEquipmentTypeName(5) &&
        !isCurrentChild("マグネ")) {
        changeChild("マグネ");
        static_cast<act::Player*>(mActor)->mPlayerFlags3 |= 0x10000;
        return;
    }

    if (mWaitingForCalcParent) {
        mWaitingForCalcParent = false;
        return;
    }

    if (!mActor->getConnectedCalcParent())
        setFailed();
}

// NON_MATCHING: codegen only. The original reloads the actor pointer for every access, while our
// build keeps the address of the actor member in a register and loads through it; the result of
// tryEquipBow() is also handed back through the shared epilogue instead of being tail-called.
// The calls, conditions and returned values are identical.
bool PlayerZoraRide::updateEquipmentChange() {
    if (static_cast<act::Player*>(mActor)->mHeldItemTypeName !=
            static_cast<act::Player*>(mActor)->getEquipmentTypeName(0) &&
        static_cast<act::Player*>(mActor)->mHeldItemTypeName !=
            static_cast<act::Player*>(mActor)->getEquipmentTypeName(7))
        return false;

    if (static_cast<act::Player*>(mActor)->mEquipmentTypeName ==
        static_cast<act::Player*>(mActor)->getEquipmentTypeName(1)) {
        if (static_cast<act::Player*>(mActor)->mEquipmentChangeTimer.value <=
            sead::Mathf::epsilon()) {
            if (static_cast<act::Player*>(mActor)->mDoCommand == -1)
                static_cast<act::Player*>(mActor)->mDoCommand = cZoraRideDoCommand;
        } else {
            static_cast<act::Player*>(mActor)->mEquipmentChangeTimer.update();
        }
    } else if (static_cast<act::Player*>(mActor)->tryEquipWeapon()) {
        return true;
    }

    if (!static_cast<act::Player*>(mActor)->isPlayingWeaponEquipAS() &&
        !static_cast<act::Player*>(mActor)->isDoingChargeAttack() &&
        mActor->getASList()->getCurrentASName(1, 1) != "CutZoraRide" &&
        static_cast<act::Player*>(mActor)->isDashInputActive()) {
        static_cast<act::Player*>(mActor)->startUnequipWeapon();
        return true;
    }

    return static_cast<act::Player*>(mActor)->tryEquipBow(false);
}

bool PlayerZoraRide::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void PlayerZoraRide::leave_() {
    if (mIsModelBound)
        mActor->clearModelBindInfo(&mModelBindInfo);

    mActor->resetConnectedCalcParent(false);
    static_cast<act::Player*>(mActor)->addHeadBodyToWorld();
}

void PlayerZoraRide::loadParams_() {}

}  // namespace uking::ai
