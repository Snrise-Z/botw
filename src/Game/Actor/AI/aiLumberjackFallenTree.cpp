#include "Game/Actor/AI/aiLumberjackFallenTree.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::ai {

LumberjackFallenTree::LumberjackFallenTree(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LumberjackFallenTree::~LumberjackFallenTree() = default;

bool LumberjackFallenTree::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LumberjackFallenTree::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LumberjackFallenTree::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LumberjackFallenTree::loadParams_() {
    getStaticParam(&mToLogAngVel_s, "ToLogAngVel");
    getStaticParam(&mMaxCheckAng_s, "MaxCheckAng");
    getStaticParam(&mCheckDis_s, "CheckDis");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mTerrorRegistAng_s, "TerrorRegistAng");
    getStaticParam(&mTerrorUnregistTimelimit_s, "TerrorUnregistTimelimit");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mIsCheckHeight_s, "IsCheckHeight");
    getStaticParam(&mTerrorOffsetPos4Falling_s, "TerrorOffsetPos4Falling");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

void LumberjackFallenTree::DamageCallbackA::call(u32* damage, s32* impulse, u32* min_damage,
                                                 u32* reaction_type, u32* damage_type,
                                                 u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    *damage = 0;
}

void LumberjackFallenTree::DamageCallbackB::call(u32* damage, s32* impulse, u32* min_damage,
                                                 u32* reaction_type, u32* damage_type,
                                                 u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    auto* mgr = uking::act::getDamageMgrDerived(mOwner->getActor());
    if (!mgr)
        return;

    const bool has_damage_flag_4 = mgr->checkDamageFlags(4);

    sead::Vector3f pos;
    mgr->getPosition(&pos);
    mOwner->calcTrunkHitPos(pos);

    if (has_damage_flag_4)
        *damage = 0;
}

}  // namespace uking::ai
