#include "Game/Actor/AI/aiLumberjackTree.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/Shape/physListShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physPolytopeShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyListShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyPolytope.h"

namespace uking::ai {

LumberjackTree::LumberjackTree(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LumberjackTree::~LumberjackTree() = default;

bool LumberjackTree::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LumberjackTree::cutRigidBodyAtHeightAndRescaleMass(bool keep_upper) {
    auto* body = sead::DynamicCast<ksys::phys::RigidBodyFromShape>(mActor->getMainBody());
    if (!body)
        return;

    body->setUpdateRequestedFlag();
    f32 min_y = sead::Mathf::maxNumber();
    f32 max_y = -sead::Mathf::maxNumber();
    const f32 old_volume = body->getVolume();
    bool changed = false;
    if (auto* list = sead::DynamicCast<ksys::phys::ListShapeRigidBody>(body)) {
        const auto* shape = list->getListShape();
        const int count = shape ? shape->getNumShapes() : 0;
        for (int i = 0; i < count; ++i) {
            auto* current = list->getListShape();
            auto* child = current ? current->getShape(i) : nullptr;
            if (auto* polytope = sead::DynamicCast<ksys::phys::PolytopeShape>(child))
                changed |= flattenPolytopeShapeAtCutHeight(polytope, keep_upper, &min_y, &max_y);
        }
        if (changed) {
            list->setMotionFlag(ksys::phys::RigidBody::MotionFlag::DirtyShape);
            if (auto* current = list->getListShape())
                current->requestHavokShapeUpdate();
        }
    } else if (auto* polytope = sead::DynamicCast<ksys::phys::PolytopeRigidBody>(body)) {
        changed = flattenPolytopeBodyAtCutHeight(polytope, keep_upper, &min_y, &max_y);
    }

    if (changed) {
        const f32 ratio = body->getVolume() / old_volume;
        if (ratio > 0.0f && ratio < 1.0f) {
            body->setMass(ratio * body->getMass());
            body->setInertiaLocal(ratio * body->getInertiaLocal());
            auto center = body->getCenterOfMassInLocal();
            constexpr f32 cut_height = 1.1f;
            center.y = ((keep_upper ? max_y : min_y) + cut_height) * 0.5f;
            body->setCenterOfMassInLocal(center);
        }
    }
    body->processUpdateRequests();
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
