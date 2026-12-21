#include "Game/Actor/AI/aiPriestBossBlowoffDamageSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PriestBossBlowoffDamageSelect::PriestBossBlowoffDamageSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

PriestBossBlowoffDamageSelect::~PriestBossBlowoffDamageSelect() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mAttackerName.~SafeStringBase();
}

bool PriestBossBlowoffDamageSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBossBlowoffDamageSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* damage_mgr = mActor->getDamageMgr()) {
        mDamageType = damage_mgr->getDamageType();
        mReactionType = damage_mgr->getReactionType();

        if (auto* derived = sead::DynamicCast<uking::act::DamageManagerBase>(damage_mgr)) {
            auto* attacker = derived->getAttacker();
            if (attacker->hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(attacker, &accessor);
                if (accessor.hasProc())
                    mAttackerName = accessor.getName();
            }
        }
    }

    changeChild("リアクション準備");
}

void PriestBossBlowoffDamageSelect::calc_() {
    // The original dereferences the current child without checking it for null.
    if (!getCurrentChild()->isFinished())
        return;

    if (isCurrentChild("リアクション準備"))
        changeToBlowoffDamageChild();
    else
        setFinished();
}

void PriestBossBlowoffDamageSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestBossBlowoffDamageSelect::loadParams_() {}

void PriestBossBlowoffDamageSelect::changeToBlowoffDamageChild() {
    auto* damage_mgr = mActor->getDamageMgr();
    if (!damage_mgr) {
        changeChild("接地ふらつき");
        return;
    }

    // Every path below ends in the same "down" reaction child. The original evaluates the
    // damage and reaction types in this order, including the comparison against the thunder
    // attacker name, so the conditions are reproduced as they are.
    if (mDamageType == 0x15 && mReactionType == 0x10) {
        changeToBlowoffDownChild();
        return;
    }

    if (mDamageType != 0x15 && mDamageType != 0x16) {
        changeToBlowoffDownChild();
        return;
    }

    if (mReactionType == 4 && mAttackerName == "PriestBossThunder") {
        changeToBlowoffDownChild();
        return;
    }

    if (mDamageType == 0x16 && mReactionType == 3) {
        changeToBlowoffDownChild();
        return;
    }

    changeToBlowoffDownChild();
}

}  // namespace uking::ai
