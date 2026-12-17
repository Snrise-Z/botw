#include "Game/Actor/AI/aiWeakPointRoot.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

WeakPointRoot::WeakPointRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WeakPointRoot::~WeakPointRoot() = default;

bool WeakPointRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WeakPointRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WeakPointRoot::loadParams_() {
    getStaticParam(&mOwnerDamage_s, "OwnerDamage");
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsSyncDamage_s, "IsSyncDamage");
    getStaticParam(&mIsShowCriticalEffect_s, "IsShowCriticalEffect");
    getStaticParam(&mIsNoReaction_s, "IsNoReaction");
}

// NON_MATCHING: pure codegen difference. The copies of the hit position and of the attacker
// position are emitted as merged 64-bit moves instead of separate per-component moves, and the
// operands of the velocity scaling are multiplied in the opposite order; the values written, the
// ray cast parameters and the comparisons are identical.
void WeakPointRoot::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (static_cast<s32>(*a1) < 1 || static_cast<s32>(*a5) < 3)
        return;

    auto* struct20 =
        sead::DynamicCast<uking::act::Struct20>(reinterpret_cast<ksys::act::Struct20Base*>(a6));
    if (struct20) {
        if (mIsShowCriticalEffect)
            struct20->mField_8 |= 0x80;
        struct20->mField_8 |= 1;
        if (*a4 != 3 || mWeakPointNoUIFlag)
            struct20->mField_8 |= 0x2001;
    }

    if (*a4 != 4)
        return;

    auto* actor = mDamageManager->mActor;
    const s32 num_attack_info = uking::act::getNumSensorAttackInfo(actor);
    for (s32 i = 0; i < num_attack_info; ++i) {
        auto* info = uking::act::getSensorAttackInfo(actor, i);
        if (!info || !info->hasAttackType(0x10))
            continue;

        sead::Vector3f end = info->mPosition;
        if (!info->mDamageSourceLink.hasProc())
            return;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->mDamageSourceLink, &accessor);

        sead::Vector3f start = accessor.getActorMtx().getTranslation();
        if (accessor.hasTag(0x19f6c13a)) {
            // The arrow moves with the game clock; lead the start of the ray cast by one frame so
            // that the check uses where the arrow was before it hit the weak point.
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

        // If the ray hit something other than the weak point, the arrow was blocked and the hit
        // must not damage the weak point.
        if (!query.hasHitSpecifiedRigidBody() && query.hasHit()) {
            *a1 = 0;
            *a2 = 0;
            *a3 = 0;
            *a4 = static_cast<u32>(-1);
            *a5 = static_cast<u32>(-1);
        }
        return;
    }
}

}  // namespace uking::ai
