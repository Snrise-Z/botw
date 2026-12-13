#include "Game/Actor/Action/actionEquipDisplay.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEquipDisplayChild.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

EquipDisplay::EquipDisplay(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EquipDisplay::~EquipDisplay() = default;

bool EquipDisplay::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EquipDisplay::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    mIsInitialized = false;
}

void EquipDisplay::leave_() {
    ksys::act::ai::Action::leave_();
}

void EquipDisplay::loadParams_() {
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

// NON_MATCHING: only register allocation differs. The actor pointer is kept in a different
// callee-saved register than in the original, which shifts the register used for the equip display
// child and for the held-equipment pointer. Every instruction, call and branch is otherwise the
// same as the original.
void EquipDisplay::calc_() {
    auto* actor = mActor;

    if (!mIsInitialized)
        mIsInitialized = true;

    if (isFinished())
        return;

    auto* base = *static_cast<uking::AITreeVariableBase**>(mEquipDisplayChild_a);
    auto* child = sead::DynamicCast<uking::act::EquipDisplayChild>(base);

    ksys::act::BaseProc* proc;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        proc = uking::act::PlayerBase::getHeldEquipmentActorMaybe(accessor);
    }

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(proc);

    if (!child || !weapon || child->mLink.hasProc()) {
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
    setFinished();
}

}  // namespace uking::action
