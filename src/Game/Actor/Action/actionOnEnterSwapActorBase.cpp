#include "Game/Actor/Action/actionOnEnterSwapActorBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

OnEnterSwapActorBase::OnEnterSwapActorBase(const InitArg& arg) : Fork(arg) {}

OnEnterSwapActorBase::~OnEnterSwapActorBase() {
    if (mSwapActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mSwapActorLink, &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::_0);
    }
}

bool OnEnterSwapActorBase::getSwapActorName(sead::FixedSafeString<64>* name) const {
    return false;
}

bool OnEnterSwapActorBase::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;

    sead::FixedSafeString<64> name;
    if (!getSwapActorName(&name))
        return true;

    if (name.isEmpty())
        return true;

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), nullptr, true, false);
    if (actor)
        mSwapActorLink.acquire(actor, false);
    else
        mSwapActorLink.reset();

    return true;
}

void OnEnterSwapActorBase::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    mSwapActorMtx = getActor()->getMtx();

    if (*mOnGroundPos_s) {
        if (uking::act::isBgGroundHit(getActor(), false)) {
            if (auto* pos = uking::act::getOnGroundContactForActor(getActor(), 0))
                mSwapActorMtx.setTranslation(*pos);
        }
    } else {
        sead::Vector3f pos;
        getActor()->getMtx().getTranslation(pos);
        ksys::act::getActorPosition(getActor(), &pos);
        mSwapActorMtx.setTranslation(pos);
    }
}

void OnEnterSwapActorBase::leave_() {
    Fork::leave_();
    mSwapActorLink.reset();
}

void OnEnterSwapActorBase::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mOnGroundPos_s, "OnGroundPos");
}

void OnEnterSwapActorBase::calc_() {
    Fork::calc_();

    if (mSwapActorLink.hasProc()) {
        auto* actor = getActor();
        // The original passes null for the optional velocity vectors.
        const sead::Vector3f& none = *static_cast<const sead::Vector3f*>(nullptr);
        if (actor->getName().findIndex("HangedLamp") != -1) {
            auto* chemical = actor->getChemicalStuff();
            // The Chemical class is not modeled yet; its state is a u8 at offset 0xc0.
            if (chemical != nullptr &&
                *reinterpret_cast<const u8*>(reinterpret_cast<const char*>(chemical) + 0xc0) != 2) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mSwapActorLink, &accessor);
                accessor.deleteLater(ksys::act::BaseProc::DeleteReason::_0);
            } else {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mSwapActorLink, &accessor);
                accessor.setProperties(mSwapActorMtx, none, none, none, false, 0, -1);
                mSwapActorLink.reset();
            }
        } else {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mSwapActorLink, &accessor);
            accessor.setProperties(mSwapActorMtx, none, none, none, false, 0, -1);
            mSwapActorLink.reset();
        }
    }

    Fork::setEndState();
}

}  // namespace uking::action
