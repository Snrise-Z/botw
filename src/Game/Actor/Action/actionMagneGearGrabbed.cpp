#include "Game/Actor/Action/actionMagneGearGrabbed.h"

#include "Game/MagneMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

MagneGearGrabbed::MagneGearGrabbed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MagneGearGrabbed::~MagneGearGrabbed() = default;

bool MagneGearGrabbed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

inline void MagneGearGrabbed::restoreDynamicMotion() {
    if (mState != State::Free) {
        if (auto* body = mActor->getMainBody())
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
        mState = State::Free;
    }
}

void MagneGearGrabbed::enter_(ksys::act::ai::InlineParamPack*) {
    mHasAcceptor = false;
    mConnectDelay.reset(60.0f);
    restoreDynamicMotion();
    mFlags.set(Flag::Changeable);
}

void MagneGearGrabbed::leave_() {
    restoreDynamicMotion();
    if (isActorDeletedOrDeleting()) {
        if (auto* mgr = MagneMgr::instance())
            mgr->requestCancelMagneGrab();
    }
}

void MagneGearGrabbed::findNearestMagneGearAcceptor() {
    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    s32 index = 0;
    ksys::act::ActorLinkConstDataAccess nearest;
    f32 min_dist = sead::Mathf::maxNumber();
    while (auto* obj = ksys::act::findLinkReferenceObj(actor, "MagneGearAcceptor", "", &index)) {
        ksys::act::ActorLinkConstDataAccess candidate;
        obj->getActorWithAccessor(candidate);
        const f32 dist = (candidate.getActorMtx().getTranslation() - pos).squaredLength();
        if (dist < min_dist) {
            nearest.acquireActor(candidate);
            min_dist = dist;
        }
        ++index;
    }

    if (!nearest.getProc()) {
        mHasAcceptor = false;
        return;
    }

    mHasAcceptor = true;
    const auto mtx = nearest.getActorMtx();
    sead::Vector3f target;
    sead::Vector3f dir;
    mtx.getBase(dir, 2);
    mtx.getTranslation(target);
    if (actor->getMtx().getBase(2).dot(dir) < 0.0f)
        dir = -dir;
    dir.normalize();
    ksys::util::makeDirMtx(mAcceptorMtx, dir, sead::Vector3f::ey, target, false);
}

void MagneGearGrabbed::loadParams_() {
    getStaticParam(&mConnectDistance_s, "ConnectDistance");
}

void MagneGearGrabbed::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
