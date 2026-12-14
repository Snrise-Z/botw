#include "Game/Actor/Action/actionEquipDisplayCreate.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEquipDisplayChild.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

// NON_MATCHING: ActorTimer's constructor initialises its timer to 1.0; the original leaves it
// at 0.0. The value is reset by calc_() before it is ever read.
EquipDisplayCreate::EquipDisplayCreate(const InitArg& arg)
    : ksys::act::ai::Action(arg), mTimer(mActor) {}

EquipDisplayCreate::~EquipDisplayCreate() = default;

bool EquipDisplayCreate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EquipDisplayCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    mState = 2;

    if (mHandle.isAllocatedOrFailed()) {
        mHandle.deleteProc();
        mHandle.deleteProcIfFailed();
    }

    if (uking::act::aiActionEquipDisplayCreateDoCreateActor(&mHandle, mActor->getMtx(),
                                                            *mEquipStandSlot_m)) {
        mState = 0;
        return;
    }

    setFailed();
}

void EquipDisplayCreate::leave_() {
    ksys::act::ai::Action::leave_();
}

void EquipDisplayCreate::loadParams_() {
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

// NON_MATCHING: only register allocation and instruction scheduling differ (the original keeps
// the actor pointer live across calls and orders the string comparisons slightly differently);
// the generated logic is identical.
void EquipDisplayCreate::calc_() {
    if (isFinished() || isFailed())
        return;

    switch (mState) {
    case 0:
        if (mHandle.hasProcCreationFailed()) {
            mHandle.deleteProcIfFailed();
            uking::act::aiActionEquipDisplayCreateDoCreateActor(&mHandle, mActor->getMtx(),
                                                                *mEquipStandSlot_m);
            return;
        }

        if (!mHandle.isProcReady())
            return;

        if (!mXLinkKey_s.isEmpty())
            ksys::xlink::xlinkSearchAndEmit(mActor, mXLinkKey_s.cstr(),
                                            ksys::xlink::SearchType::Both, nullptr);

        mState = 1;
        if (*mDelayTimer_s > 0.0f) {
            mTimer.reset(*mDelayTimer_s);
            return;
        }
        break;
    case 1:
        mTimer.update();
        if (mTimer.getValue() <= sead::Mathf::epsilon())
            break;
        return;
    default:
        return;
    }

    auto* actor = mActor;
    auto* proc = mHandle.releaseAndWakeProc();
    if (!proc || !sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
        uking::act::aiActionEquipDisplayCreateDoCreateActor(&mHandle, actor->getMtx(),
                                                            *mEquipStandSlot_m);
        mState = 0;
        return;
    }

    auto* base = *static_cast<uking::AITreeVariableBase**>(mEquipDisplayChild_a);
    auto* child = sead::DynamicCast<uking::act::EquipDisplayChild>(base);
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(proc);

    if (!child || !weapon) {
        if (weapon)
            weapon->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFailed();
        return;
    }

    if (!mEquipStandNode_m.isEmpty() && uking::act::hasModelBone(actor, mEquipStandNode_m)) {
        weapon->equip(-1, actor, mEquipStandNode_m.cstr(), "isGuard", false, false);
    } else {
        switch (weapon->mWeaponType) {
        case 0:
            if (!mSwordEquipNode_s.isEmpty() && uking::act::hasModelBone(actor, mSwordEquipNode_s))
                weapon->equip(-1, actor, mSwordEquipNode_s.cstr(), "isGuard", false, false);
            else
                weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        case 1:
            if (!mLSwordEquipNode_s.isEmpty() &&
                uking::act::hasModelBone(actor, mLSwordEquipNode_s))
                weapon->equip(-1, actor, mLSwordEquipNode_s.cstr(), "isGuard", false, false);
            else
                weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        case 2:
            if (!mSpearEquipNode_s.isEmpty() && uking::act::hasModelBone(actor, mSpearEquipNode_s))
                weapon->equip(-1, actor, mSpearEquipNode_s.cstr(), "isGuard", false, false);
            else
                weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        case 3:
            if (!mBowEquipNode_s.isEmpty() && uking::act::hasModelBone(actor, mBowEquipNode_s))
                weapon->equip(-1, actor, mBowEquipNode_s.cstr(), "isGuard", false, false);
            else
                weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        case 4:
            if (!mShieldEquipNode_s.isEmpty() &&
                uking::act::hasModelBone(actor, mShieldEquipNode_s))
                weapon->equip(-1, actor, mShieldEquipNode_s.cstr(), "isGuard", false, false);
            else
                weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        default:
            weapon->equip(-1, actor, "Root", "isGuard", false, false);
            break;
        }
    }

    child->mLink.acquire(proc, false);
    mState = 2;
    setFinished();
}

}  // namespace uking::action
