#include "Game/Actor/AI/aiHangedLamp.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

HangedLamp::HangedLamp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HangedLamp::~HangedLamp() = default;

bool HangedLamp::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HangedLamp::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mDisableImpulseByArrow_s)
        addDamageCallback(mActor, 2, &mDamageCallback);

    changeChild("待機");
}

void HangedLamp::calc_() {
    auto* life = getActor()->getLife();
    if (!life || *life > 0)
        return;

    if (isCurrentChild("待機"))
        changeChild("発火");
}

void HangedLamp::leave_() {
    if (*mDisableImpulseByArrow_s)
        removeDamageCallbackTiming(mActor, &mDamageCallback);
}

void HangedLamp::loadParams_() {
    getStaticParam(&mDisableImpulseByArrow_s, "DisableImpulseByArrow");
}

void HangedLamp::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    // a1 is the damage, a5 the damage type and a6 the damage information object.
    if (static_cast<s32>(*a1) < 1)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mgr->getDamageSourceProcLink(), &accessor))
        return;

    // Only hits from actors with this tag are allowed to damage the lamp.
    if (!accessor.hasTag(0x19f6c13a))
        return;

    // Clear the damage and the damage type so that the hit is ignored.
    *a1 = 0;
    *a5 = -1;

    auto* struct20 =
        sead::DynamicCast<uking::act::Struct20>(reinterpret_cast<ksys::act::Struct20Base*>(a6));
    if (struct20)
        struct20->mField_8 = 0;
}

}  // namespace uking::ai
