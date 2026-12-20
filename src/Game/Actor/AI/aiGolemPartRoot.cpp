#include "Game/Actor/AI/aiGolemPartRoot.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "Game/Actor/actOnGroundContact.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectChemicalType.h"

namespace uking::ai {

// Material attribute bit set on materials whose element is affected by ice magic.
static constexpr u32 cIceMagicMaterialAttr = 1u << 15;

GolemPartRoot::GolemPartRoot(const InitArg& arg) : ReuseBulletPartsRoot(arg) {}

GolemPartRoot::~GolemPartRoot() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLinkedActor, &accessor);
    if (accessor.hasProc() && accessor.isStateSleep())
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

// NON_MATCHING: only the layout of the "return false" block differs; the compiler keeps two
// separate copies of it instead of tail-merging them into one shared block. The instructions,
// the stored values and the calls are identical.
bool GolemPartRoot::init_(sead::Heap* heap) {
    if (!ReuseBulletPartsRoot::init_(heap))
        return false;

    const auto* chemical_type = mActor->getParam()->getRes().mGParamList->getChemicalType();
    const sead::SafeStringBase<char>& actor_name = chemical_type ?
                                                       chemical_type->mEmitChemicalActor.ref() :
                                                       sead::SafeStringBase<char>::cEmptyString;

    if (!actor_name.isEmpty()) {
        ksys::act::InstParamPack params;
        params->addMatrix(mActor->getMtx());
        params->add(10.0f, "ScaleTime");
        params->add(true, "IsReuseActor");
        ksys::act::ActorCreator::addScale(params, *mChemFieldScale_s);
        params->add(false, "IsUseAtCollision");

        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            actor_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
            true, false);

        if (!actor) {
            if (!uking::ai::isActorSpawnBlocked())
                return false;
        } else {
            if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(actor)) {
                if (auto* source = sead::DynamicCast<uking::act::Bullet>(mActor);
                    source && source->getCreateArgBaseProcLink().hasProc()) {
                    bullet->setOwner(source->getCreateArgBaseProcLink());
                    bullet->setAttackerMaybe(source->getCreateArgBaseProcLink());
                }
                bullet->mLinkedActorLink.acquire(mActor, false);
            }
            mLinkedActor.acquire(actor, false);
        }
    }

    return true;
}

// NON_MATCHING: only register allocation and if-conversion differ; the original keeps the
// ice-magic branch and assigns the flags separately, while this build if-converts it into two
// conditional selects and uses swapped registers. The stored values and the calls are identical.
void GolemPartRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ReuseBulletPartsRoot::enter_(params);

    bool ice_magic_active = false;
    bool burn_active = false;

    if (auto* chemical = mActor->getChemical()) {
        for (s32 i = 0, n = chemical->getNumStuff(); i < n; ++i) {
            // The stuff objects are chemical objects; getStuff returns them as the generic chm
            // type but their element state and material are the ones modelled by Chemical.
            auto* stuff = reinterpret_cast<ksys::act::Chemical*>(chemical->getStuff(i));
            if (!stuff)
                continue;

            if (*mGolemPartInitialBurn_a) {
                burn_active = true;
                if (stuff->mElementState != ksys::act::ElementState::Burning)
                    stuff->setElementState(0, 2, false, true, false);
            } else if (stuff->mElementState == ksys::act::ElementState::Burning) {
                stuff->resetElementState();
            }

            if (stuff->mMaterial->attribute.ref() & cIceMagicMaterialAttr) {
                if (*mGolemPartInitialIceMagic_a) {
                    stuff->mElementPowerFlags &= ~2;
                    ice_magic_active = true;
                } else {
                    stuff->mElementPowerFlags |= 2;
                }
            }
        }
    }

    if (ice_magic_active || burn_active) {
        if (!mActiveAS_s.isEmpty())
            changeAS(mActiveAS_s.cstr(), false, 0, 0);
        mActor->xlinkEventOn(0x1a, true, false);
    } else {
        if (!mNormalAS_s.isEmpty())
            changeAS(mNormalAS_s.cstr(), false, 0, 0);
        mActor->xlinkEventOn(0x1a, false, false);
    }
}

void GolemPartRoot::calc_() {
    ReuseBulletPartsRoot::calc_();
}

void GolemPartRoot::leave_() {
    ReuseBulletPartsRoot::leave_();
}

// NON_MATCHING: only register allocation differs; the loop counter and the contact pointer are
// assigned to swapped registers. The instructions, the calls and the stored values are identical.
bool GolemPartRoot::checkGroundContact() {
    auto* actor = mActor;
    if (!uking::act::hasSteepContact(actor, false) && !uking::act::isBgGroundHit(actor, false))
        return false;

    const uking::act::OnGroundContact* contact = nullptr;
    for (s32 i = 0, n = uking::act::getNumOnGroundContactsForActor(actor); i < n; ++i) {
        contact = uking::act::getOnGroundContactForActor(actor, i);
        if (contact)
            break;
    }
    if (!contact) {
        for (s32 i = 0, n = uking::act::getNumSteepContactsForActor(actor); i < n; ++i) {
            contact = uking::act::getSteepContact(actor, i);
            if (contact)
                break;
        }
    }

    if (contact && uking::act::isActorChemicalStateActiveForOwnTypeMaybe(mActor, -1))
        warpSleepingLinkedActorToPos(contact->position);

    return true;
}

void GolemPartRoot::warpSleepingLinkedActorToPos(const sead::Vector3f& pos) {
    if (!mLinkedActor.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLinkedActor, &accessor);
    if (!accessor.hasProc() || !accessor.isStateSleep())
        return;

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    mtx.setTranslation(pos);
    accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
}

void GolemPartRoot::loadParams_() {
    ReuseBulletPartsRoot::loadParams_();
    getStaticParam(&mChemFieldScale_s, "ChemFieldScale");
    getStaticParam(&mNormalAS_s, "NormalAS");
    getStaticParam(&mActiveAS_s, "ActiveAS");
    getAITreeVariable(&mGolemPartInitialIceMagic_a, "GolemPartInitialIceMagic");
    getAITreeVariable(&mGolemPartInitialBurn_a, "GolemPartInitialBurn");
}

}  // namespace uking::ai
