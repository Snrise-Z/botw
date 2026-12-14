#include "Game/Actor/Action/actionForceGetUpFreeze.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForceGetUpFreeze::ForceGetUpFreeze(const InitArg& arg) : Freeze(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; the member's destructor itself is a no-op.
ForceGetUpFreeze::~ForceGetUpFreeze() {
    mASName_s.~SafeStringBase();
}

bool ForceGetUpFreeze::init_(sead::Heap* heap) {
    return Freeze::init_(heap);
}

// NON_MATCHING: instruction scheduling and stack frame layout differ (the matrix columns are
// loaded in a different order and the frame is 16 bytes larger); the logic and calls are
// identical.
void ForceGetUpFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);

    if (auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(getActor()))
        dynamic_actor->setRagdollMode(false);

    const sead::Matrix34f& actor_mtx = getActor()->getMtx();
    const sead::Vector3f forward{actor_mtx(0, 2), actor_mtx(1, 2), actor_mtx(2, 2)};
    const sead::Vector3f pos{actor_mtx(0, 3), actor_mtx(1, 3), actor_mtx(2, 3)};

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, forward, sead::Vector3f::ey, pos);
    getActor()->setMtx(mtx);

    if (auto* cc = getActor()->getCharacterController()) {
        const sead::Vector3f front_dir{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
        uking::act::setCharacterControllerFrontDir(cc, front_dir);
    }

    mState = 0;
    Freeze::enter_(params);
}

void ForceGetUpFreeze::leave_() {
    Freeze::leave_();
}

void ForceGetUpFreeze::loadParams_() {
    Freeze::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: the compiler tests the two states in the opposite order and places the case
// bodies in a different order; the logic is identical.
void ForceGetUpFreeze::calc_() {
    if (mState == 1) {
        static_cast<ksys::act::WeaponBase*>(getActor())
            ->setVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
        static_cast<ksys::act::WeaponBase*>(getActor())
            ->setAngularVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
        ++mState;
        return;
    }

    if (mState == 2) {
        Freeze::calc_();
        return;
    }

    mState = 1;
}

}  // namespace uking::action
