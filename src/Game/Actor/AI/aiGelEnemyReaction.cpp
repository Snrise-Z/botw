#include "Game/Actor/AI/aiGelEnemyReaction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGelEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

GelEnemyReaction::GelEnemyReaction(const InitArg& arg) : EnemyDefaultReaction(arg) {}

GelEnemyReaction::~GelEnemyReaction() = default;

bool GelEnemyReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

// NON_MATCHING: codegen only. The temporary "EatWeapon" string and the parts-actor lookup are
// materialised in a different order, and the string's two words are stored with two separate
// stores instead of one paired store. The calls and the resulting behaviour are identical.
void GelEnemyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);

    if (auto* gel = sead::DynamicCast<uking::act::GelEnemy>(mActor))
        gel->mFlags.set(uking::act::GelEnemy::Flag::DisableBodyRoll);

    if (isDead()) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), "EatWeapon");
            if (link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&link, &accessor);

                const sead::Vector3f velocity(0.0f, 0.2f, 0.0f);
                accessor.setProperties(mActor->getMtx(), &velocity, nullptr, nullptr, false, 0, -1);
            }
        }
    }
}

// NON_MATCHING: codegen only. The original spills the chemical type returned by
// getGParamChemicalType to a stack slot and reloads it; this build keeps it in a register, which
// also makes the stack frame smaller. The calls and the resulting behaviour are identical.
void GelEnemyReaction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        const s32 chemical_type = uking::act::getGParamChemicalType(mActor);
        if (chemical_type != 0) {
            auto* chemical = mActor->getChemicalStuff();
            if (!uking::act::isChemicalStateActiveForType(chemical_type, chemical)) {
                if (!isCurrentChild("ケミカル鎮静") && !isCurrentChild("死亡")) {
                    changeChild("ケミカル鎮静");
                    return;
                }
            }
        }
    } else {
        // The result is not used; the call is kept because the original makes it too.
        child->isChangeable();
    }

    EnemyDefaultReaction::calc_();
}

void GelEnemyReaction::leave_() {
    if (auto* gel = sead::DynamicCast<uking::act::GelEnemy>(mActor))
        gel->mFlags.reset(uking::act::GelEnemy::Flag::DisableBodyRoll);

    EnemyDefaultReaction::leave_();
}

void GelEnemyReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
}

// NON_MATCHING: codegen only. The compiler encodes the unsigned range check as "at most 6"
// instead of "at least 7"; the branch target and the resulting behaviour are identical.
bool GelEnemyReaction::handleDamageWithoutFlinch(s32 damage_type) {
    const u32 n = damage_type + 1;
    // The mask marks the damage types that this override leaves to the base reaction.
    if (n < 7 && ((0x7d >> static_cast<u8>(n)) & 1))
        return false;

    changeChild("小ダメージ");
    return true;
}

}  // namespace uking::ai
