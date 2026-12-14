#include "Game/Actor/Action/actionForkEmitExpandFieldWithCreate.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectChemicalType.h"

namespace uking::action {

ForkEmitExpandFieldWithCreate::ForkEmitExpandFieldWithCreate(const InitArg& arg)
    : ForkEmitExpandField(arg) {}

// NON_MATCHING: the guard selecting between removing the parts actor and deleting the standalone
// actor is compiled as two separate tests in the opposite block order; the logic is identical.
ForkEmitExpandFieldWithCreate::~ForkEmitExpandFieldWithCreate() {
    auto* parts = mActor->getPartsActorList();
    if (parts && *mIsSetPartsLink_s) {
        ksys::act::removeActorPartsActorRef(parts, mPartsKey_s);
    } else if (mEmitterActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mEmitterActorLink, &accessor);
        if (accessor.isStateSleep())
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

// NON_MATCHING: the two-part guards are compiled as separate tests instead of combined conditional
// comparisons, and the temporaries are assigned to different registers; the logic is identical.
bool ForkEmitExpandFieldWithCreate::init_(sead::Heap* heap) {
    if (!ForkEmitExpandField::init_(heap))
        return false;

    auto* parts = mActor->getPartsActorList();
    const auto* chemical_type = mActor->getParam()->getRes().mGParamList->getChemicalType();
    const sead::SafeStringBase<char>& actor_name = chemical_type ?
                                                       chemical_type->mEmitChemicalActor.ref() :
                                                       sead::SafeStringBase<char>::cEmptyString;

    if (parts && *mIsSetPartsLink_s) {
        if (!ksys::act::addActorPartsActorRef(parts, mPartsKey_s, heap))
            return false;
        if (ksys::act::getActorPartsActor(parts, mPartsKey_s).hasProc())
            return true;
    }

    if (!actor_name.isEmpty()) {
        ksys::act::InstParamPack params;
        params->addMatrix(mActor->getMtx());
        ksys::act::ActorCreator::addScale(params, *mScale_s);
        params->add(*mScaleTime_s, "ScaleTime");
        params->add(*mIsReuseActor_s, "IsReuseActor");

        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            actor_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
            true, false);

        if (!actor) {
            if (!uking::ai::isActorSpawnBlocked())
                return false;
        } else {
            if (sead::IsDerivedFrom<uking::act::Bullet>(actor)) {
                auto* bullet = static_cast<uking::act::Bullet*>(actor);
                bullet->setOwner(mActor);
                bullet->setAttackerMaybe(mActor);
                bullet->mLinkedActorLink.acquire(mActor, false);
            }

            if (!parts || !*mIsSetPartsLink_s)
                mEmitterActorLink.acquire(actor, false);
            else
                ksys::act::setActorPartsActor(parts, mPartsKey_s, actor);
        }
    }

    return true;
}

void ForkEmitExpandFieldWithCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkEmitExpandField::enter_(params);
    emitFieldActor(mActor->getMtx());
}

void ForkEmitExpandFieldWithCreate::leave_() {
    ForkEmitExpandField::leave_();
}

void ForkEmitExpandFieldWithCreate::loadParams_() {
    ForkEmitExpandField::loadParams_();
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsReuseActor_s, "IsReuseActor");
    getStaticParam(&mIsSetPartsLink_s, "IsSetPartsLink");
}

void ForkEmitExpandFieldWithCreate::calc_() {
    ForkEmitExpandField::calc_();
}

// NON_MATCHING: the two-part guard is compiled as two separate tests instead of a single combined
// conditional comparison; the logic is identical.
ksys::act::BaseProcLink& ForkEmitExpandFieldWithCreate::getEmitterActorLink() {
    auto* parts = mActor->getPartsActorList();
    if (parts && *mIsSetPartsLink_s)
        return ksys::act::getActorPartsActor(parts, mPartsKey_s);

    return mEmitterActorLink;
}

}  // namespace uking::action
