#include "Game/Actor/actGiantArmor.h"

#include <heap/seadHeap.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGiantArmor.h"

namespace uking::act {

GiantArmor::GiantArmor(const CreateArg& arg) : DynamicActor(arg), mChemicalState{this} {}

// NON_MATCHING: the critical section address is recomputed for the destructor call instead of
// being kept live across the preceding destructor calls; the destruction sequence is identical.
GiantArmor::~GiantArmor() = default;

GiantArmor* GiantArmor::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) GiantArmor(arg);
}

void GiantArmor::onEnterCalcInit() {
    mChemicalFlagsDirty = 0;
    mChemicalState.mFlags.makeAllZero();
    DynamicActor::onEnterCalcInit();
}

// NON_MATCHING: the addresses of the two owner links are materialised in the opposite order
// before the link assignment; the code is otherwise identical.
void GiantArmor::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    DynamicActor::preCalcBegin(setter);

    if (!mChemicalFlagsDirty)
        updateGiantArmorChemicalFlags(&mChemicalState, nullptr);

    mChemicalFlagsDirty = 0;
    mOwnerLink = mOwnerLinkStaging;
    mOwnerSlot = mOwnerSlotStaging;
}

// NON_MATCHING: the second blend factor is materialised before the integer arguments of
// startAnimationMaybe; the call is otherwise identical.
void GiantArmor::preCalc() {
    DynamicActor::preCalc();

    auto* owner = sead::DynamicCast<ksys::act::Actor>(mOwnerLink.getProc(nullptr, nullptr));
    if (!owner)
        return;

    auto* ownerASList = owner->getASList();
    auto* asList = mASList;
    for (s32 slot = 2; slot >= 0; --slot) {
        for (s32 seqBank = 2; seqBank >= 0; --seqBank) {
            const sead::SafeString& name = ownerASList->getCurrentASName(slot, seqBank);
            if (name.isEmpty())
                continue;
            if (!asList->hasAS(name))
                continue;

            asList->startAnimationMaybe(-1.0f, -1.0f, name, 0, 0, true);
            return;
        }
    }
}

void GiantArmor::postCalc() {
    DynamicActor::postCalc();

    if (auto* owner = sead::DynamicCast<ksys::act::Actor>(mOwnerLink.getProc(nullptr, this)))
        setModelOpacity(owner->getModelOpacity());
}

void GiantArmor::postSensorCalc() {
    DynamicActor::postSensorCalc();
}

bool GiantArmor::canWakeUp_() {
    if (!Actor::canWakeUp_())
        return false;

    auto* owner = sead::DynamicCast<ksys::act::Actor>(mOwnerLinkStaging.getProc(nullptr, nullptr));
    if (owner && !owner->isCalc())
        return false;

    return true;
}

ksys::act::Actor* GiantArmor::getAttachedActor() {
    return sead::DynamicCast<ksys::act::Actor>(mOwnerLink.getProc(nullptr, nullptr));
}

bool GiantArmor::shouldUnload(u32* out_reason) {
    return false;
}

void GiantArmor::getDamageRate(f32* out_scale, s32* out_type, const u32* info) {
    if (mChemicalState.mDamageRateProvider) {
        mChemicalState.mDamageRateProvider->getDamageRate(out_scale, out_type, info);
        return;
    }

    const auto* giantArmor = getParam()->getRes().mGParamList->getGiantArmor();
    const f32 scale = giantArmor->mDamageScale.ref();
    s32 type = static_cast<s32>(info[2]);
    if (scale <= 0.0f)
        type = 1;

    if (out_scale)
        *out_scale = scale;
    if (out_type)
        *out_type = type;
}

bool GiantArmor::setOwnerLink(ksys::act::BaseProc* owner, s32 slot) {
    sead::ScopedLock<sead::CriticalSection> lock(&mOwnerLinkLock);
    mOwnerLinkStaging.acquire(owner, false);
    mOwnerSlotStaging = slot;
    return true;
}

void GiantArmor::updateChemicalFlagsIfLinkedActorMaybe(ksys::act::BaseProc* proc) {
    if (!mOwnerLinkStaging.hasProcById(proc) && !mOwnerLink.hasProcById(proc))
        return;

    updateGiantArmorChemicalFlags(&mChemicalState, proc);
    mChemicalFlagsDirty = 1;
}

}  // namespace uking::act
