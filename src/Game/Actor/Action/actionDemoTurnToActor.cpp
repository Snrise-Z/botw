#include "Game/Actor/Action/actionDemoTurnToActor.h"

#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUniqueNameSearch.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

// NON_MATCHING: the compiler orders the delegate field stores differently and emits a redundant
// vtable store while destroying the search object; the logic and calls are identical.
void findActorByNameAndUniqueName(ksys::act::ai::ActionBase*, ksys::act::BaseProcLink* out_link,
                                  const sead::SafeString& actor_name,
                                  const sead::SafeString& unique_name) {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    if (!mgr)
        return;

    if (unique_name.isEmpty()) {
        auto* proc = mgr->getProc(actor_name, ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        if (!proc)
            return;
        if (!sead::IsDerivedFrom<ksys::act::Actor>(proc))
            return;
        out_link->acquire(proc, false);
        return;
    }

    sead::Delegate1<ksys::act::ActorUniqueNameSearch, ksys::act::BaseProc*> delegate;
    ksys::act::ActorUniqueNameSearch search(unique_name);
    delegate.bind(&search, &ksys::act::ActorUniqueNameSearch::search);
    mgr->forEachProc(actor_name, delegate, ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
    if (search.mLink.hasProc())
        *out_link = search.mLink;
}

DemoTurnToActor::DemoTurnToActor(const InitArg& arg) : TurnToActor(arg) {}

DemoTurnToActor::~DemoTurnToActor() = default;

bool DemoTurnToActor::init_(sead::Heap* heap) {
    return TurnToActor::init_(heap);
}

// NON_MATCHING: the compiler keeps the actor's position in floating-point temporaries instead of
// copying the three words unchanged, which changes the register allocation of the whole function:
// the actor pointer stays live in a register (so it is not reloaded) and two neighbouring matrix
// stores are paired up. Codegen only; every call, condition and stored value is identical.
void DemoTurnToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnToActor::enter_(params);
    mFlags.set(Flag::Changeable);

    auto* actor = mActor;
    findActorByNameAndUniqueName(this, &mLink, mActorName_d, mUniqueName_d);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLink, &accessor);
    if (!accessor.hasProc()) {
        mMtx = actor->getMtx();
        return;
    }

    // Turn towards the linked actor: its position relative to the actor gives the forward axis,
    // the actor's own rotation base is used when the two positions coincide.
    const sead::Vector3f translation = actor->getMtx().getTranslation();
    sead::Vector3f dir = accessor.getActorMtx().getTranslation() - translation;
    dir.y = 0.0f;
    dir.normalize();
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = actor->getMtx().getBase(2);

    sead::Vector3f right = sead::Vector3f::ey.cross(dir);
    right.normalize();

    mMtx.setBase(0, right);
    mMtx.setBase(1, sead::Vector3f::ey);
    mMtx.setBase(2, dir);
    mMtx.setTranslation(translation);

    if (auto* cc = actor->getCharacterController()) {
        cc->setRequestedVelocity(mMtx.getBase(2));
        cc->setMtxForWarp(mMtx);
    } else if (auto* body = actor->getMainBody()) {
        body->setTransform(mMtx, ksys::phys::PropagateToLinkedMotions(true));
    } else {
        actor->setMtxAndFlag(mMtx);
    }
}

sead::Matrix34f DemoTurnToActor::getRootMtxMaybe() {
    sead::Matrix34f mtx = mMtx;
    mtx.setTranslation(TurnToActor::getRootMtxMaybe().getTranslation());
    return mtx;
}

void DemoTurnToActor::leave_() {
    TurnToActor::leave_();
}

void DemoTurnToActor::loadParams_() {
    TurnToActor::loadParams_();
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void DemoTurnToActor::calc_() {
    TurnToActor::calc_();
}

}  // namespace uking::action
