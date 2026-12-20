#include "Game/Actor/AI/aiLumberjackTree.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::ai {

LumberjackTree::LumberjackTree(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LumberjackTree::~LumberjackTree() = default;

bool LumberjackTree::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LumberjackTree::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LumberjackTree::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LumberjackTree::loadParams_() {
    getStaticParam(&mFallInterval_s, "FallInterval");
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
    getStaticParam(&mCutOffsetLower_s, "CutOffsetLower");
    getStaticParam(&mCutOffsetUpper_s, "CutOffsetUpper");
    getStaticParam(&mAlphaLower_s, "AlphaLower");
    getStaticParam(&mAlphaSpeed_s, "AlphaSpeed");
    getMapUnitParam(&mCutRate_m, "CutRate");
    getMapUnitParam(&mAngleY_m, "AngleY");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

void LumberjackTree::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                          u32* reaction_type, u32* damage_type, u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    auto* mgr = uking::act::getDamageMgrDerived(mOwner->getActor());

    // The position of the damage is not used.
    sead::Vector3f pos = sead::Vector3f::zero;
    s32 attack_dir_type = -1;
    bool has_damage_flag_4 = false;

    if (mgr) {
        mgr->getAttackDirType(&attack_dir_type);
        mgr->getPosition(&pos);
        has_damage_flag_4 = mgr->checkDamageFlags(4);
    }

    // Only normal hits from the left or the right of the tree are applied; hits with the damage
    // types 0x1d to 0x1f and hits with damage flag 4 are handled by the tree itself.
    if (!uking::act::isSideAttackDirTypeMaybe(attack_dir_type) ||
        static_cast<u32>(*damage_type - 0x1d) < 3 || has_damage_flag_4)
        *damage = 0;
}

}  // namespace uking::ai
