#include "Game/Actor/AI/aiKokkoRoot.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

KokkoRoot::KokkoRoot(const InitArg& arg) : PreyRoot(arg) {}

KokkoRoot::~KokkoRoot() = default;

bool KokkoRoot::init_(sead::Heap* heap) {
    return PreyRoot::init_(heap);
}

void KokkoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyRoot::enter_(params);
}

void KokkoRoot::leave_() {
    PreyRoot::leave_();
}

void KokkoRoot::loadParams_() {
    PreyRoot::loadParams_();
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

void KokkoRoot::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                     u32* damage_type, u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (static_cast<s32>(*damage_type) == -1)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mgr->getAttacker(), &accessor);

    // Only hits from the actor named by the "AvoidCountActorName" parameter are cancelled.
    if (accessor.getName() != mAvoidCountActorName)
        return;

    // Clear the damage and the damage type so that the hit is ignored.
    *damage = 0;
    *damage_type = -1;

    auto* struct20 = sead::DynamicCast<uking::act::Struct20>(
        reinterpret_cast<ksys::act::Struct20Base*>(damage_info));
    if (struct20)
        struct20->mField_8 = 0;
}

}  // namespace uking::ai
