#include "Game/Actor/AI/aiMiniGolemReaction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGolemChemicalController.h"

namespace uking::ai {

MiniGolemReaction::MiniGolemReaction(const InitArg& arg) : EnemyDefaultReaction(arg) {}

MiniGolemReaction::~MiniGolemReaction() = default;

bool MiniGolemReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void MiniGolemReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);
}

void MiniGolemReaction::leave_() {
    EnemyDefaultReaction::leave_();
}

void MiniGolemReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

void MiniGolemReaction::calc_() {
    EnemyDefaultReaction::calc_();
}

bool MiniGolemReaction::handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                                   s32 damage_type) {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base);
    // Once one of the golem's parts has vanished, lighter hits are handled like a 0x16 hit.
    if (damage_type < 0x16 && uking::act::hasGolemPartChemicalVanished(controller))
        damage_type = 0x16;

    return EnemyDefaultReaction::handleDamageInCurrentState(damage_mgr, damage_type);
}

void MiniGolemReaction::changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr,
                                               s32 damage_type, bool is_silent_kill,
                                               ksys::act::ai::InlineParamPack* params) {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base);
    if (damage_type < 0x16 && uking::act::hasGolemPartChemicalVanished(controller))
        damage_type = 0x16;

    EnemyDefaultReaction::changeToDamageReaction(damage_mgr, damage_type, is_silent_kill, params);
}

}  // namespace uking::ai
