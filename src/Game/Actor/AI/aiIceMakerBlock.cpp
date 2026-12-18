#include "Game/Actor/AI/aiIceMakerBlock.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

IceMakerBlock::IceMakerBlock(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

IceMakerBlock::~IceMakerBlock() = default;

bool IceMakerBlock::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IceMakerBlock::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void IceMakerBlock::leave_() {
    ksys::act::ai::Ai::leave_();
}

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

void IceMakerBlock::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    // a1 holds the damage and a5 the damage type. A hit only shatters the block when it is a
    // normal hit coming from an actor that may break ice-maker blocks; the damage type is then
    // turned into the one that breaks the block (0x22).
    if (*a5 != 1)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!mgr || !ksys::act::acquireActor(mgr->getDamageSourceProcLink(), &accessor))
        return;

    // Only hits from actors that may break ice-maker blocks (or from ancient weapons) shatter
    // the block.
    if (!accessor.hasTag(ksys::act::tags::CanBreakIceMakerBlock) &&
        !accessor.hasTag(ksys::act::tags::AncientWeapon))
        return;

    *a1 = 1;
    *a5 = 0x22;
}

}  // namespace uking::ai
