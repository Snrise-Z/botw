#include "Game/Actor/AI/aiWeakPointRoot.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler folds the zero-initialisation of the damage
// callback's event id and its two flag bytes into a single eight-byte store, so this function is
// one instruction shorter than the original.
WeakPointRoot::WeakPointRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeakPointRoot::~WeakPointRoot() = default;

bool WeakPointRoot::init_(sead::Heap* heap) {
    mOwnerActorLink = mActor->getCreateArgBaseProcLink();
    mOwnerActorLink.hasProc();
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
    return true;
}

void WeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WeakPointRoot::leave_() {
    if (auto* mgr = mActor->getDamageMgr())
        mgr->removeDamageCallback(&mDamageCallback);
}

s32 WeakPointRoot::getDamageType(ksys::act::IDamageManager* mgr) {
    return mgr->getDamageType();
}

u32 WeakPointRoot::getDamageFlags(ksys::act::IDamageManager* mgr) {
    if (auto* damage = sead::DynamicCast<act::DamageMgr>(mgr))
        return damage->mDamageFlags;
    return 0;
}

void WeakPointRoot::loadParams_() {
    getStaticParam(&mOwnerDamage_s, "OwnerDamage");
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsSyncDamage_s, "IsSyncDamage");
    getStaticParam(&mIsShowCriticalEffect_s, "IsShowCriticalEffect");
    getStaticParam(&mIsNoReaction_s, "IsNoReaction");
}

// NON_MATCHING: pure codegen differences (merged wide vector copies, scaled operand order)
void WeakPointRoot::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                         u32* reaction_type, u32* damage_type, u64 damage_info) {
    if (static_cast<s32>(*damage) < 1 || static_cast<s32>(*damage_type) < 3)
        return;

    auto* struct20 = sead::DynamicCast<uking::act::Struct20>(
        reinterpret_cast<ksys::act::Struct20Base*>(damage_info));
    if (struct20) {
        if (mIsShowCriticalEffect)
            struct20->mField_8 |= 0x80;
        struct20->mField_8 |= 1;
        if (*reaction_type != 3 || mWeakPointNoUIFlag)
            struct20->mField_8 |= 0x2001;
    }

    if (*reaction_type != 4)
        return;

    auto* actor = mDamageManager->mActor;
    const s32 num_attack_info = uking::act::getNumSensorAttackInfo(actor);
    for (s32 i = 0; i < num_attack_info; ++i) {
        auto* info = uking::act::getSensorAttackInfo(actor, i);
        if (!info || !info->hasAttackType(0x10))
            continue;

        sead::Vector3f end = info->mPosition;
        if (!info->mAttackerLink.hasProc())
            return;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->mAttackerLink, &accessor);

        sead::Vector3f start = accessor.getActorMtx().getTranslation();
        if (accessor.hasTag(0x19f6c13a)) {
            // The attacker actor has this tag: lead the ray start by one frame using its
            // velocity.
            const f32 delta = ksys::VFR::instance()->getDeltaFrame();
            const sead::Vector3f& velocity = ksys::act::acc::getVelocity(accessor);
            start.x -= velocity.x * delta;
            start.y -= velocity.y * delta;
            start.z -= velocity.z * delta;
        }

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setStart(start);
        query.setEnd(end);
        query.enableLayer(ksys::phys::ContactLayer::EntityRagdoll);
        query.enableLayer(ksys::phys::ContactLayer::EntityNPC);
        query.enableLayer(ksys::phys::ContactLayer::EntityObject);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        query.setRigidBody(actor->getMainBody());
        query.worldRayCast(ksys::phys::ContactLayerType::Entity);

        // The ray hit something, but not the rigid body that was specified: clear the hit.
        if (!query.hasHitSpecifiedRigidBody() && query.hasHit()) {
            *damage = 0;
            *impulse = 0;
            *min_damage = 0;
            *reaction_type = static_cast<u32>(-1);
            *damage_type = static_cast<u32>(-1);
        }
        return;
    }
}

}  // namespace uking::ai
