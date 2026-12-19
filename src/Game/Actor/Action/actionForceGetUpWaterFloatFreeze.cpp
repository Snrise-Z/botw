#include "Game/Actor/Action/actionForceGetUpWaterFloatFreeze.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForceGetUpWaterFloatFreeze::ForceGetUpWaterFloatFreeze(const InitArg& arg)
    : WaterFloatFreeze(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; the member's destructor itself is a no-op.
ForceGetUpWaterFloatFreeze::~ForceGetUpWaterFloatFreeze() {
    mASName_s.~SafeStringBase();
}

bool ForceGetUpWaterFloatFreeze::init_(sead::Heap* heap) {
    return WaterFloatFreeze::init_(heap);
}

// NON_MATCHING: the original sets up a register before the call to
// ksys::util::makeMtxFromForwardAndUp() that the callee never reads; the calls, the values stored
// and the rest of the instructions are identical.
void ForceGetUpWaterFloatFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);

    if (auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(getActor()))
        dynamic_actor->setRagdollMode(false);

    const sead::Matrix34f& actor_mtx = getActor()->getMtx();

    sead::Matrix34f mtx;
    sead::Vector3f pos;
    pos.x = actor_mtx(0, 3);
    pos.y = actor_mtx(1, 3);
    pos.z = actor_mtx(2, 3);
    sead::Vector3f facing_dir{actor_mtx(0, 2), actor_mtx(1, 2), actor_mtx(2, 2)};

    ksys::util::makeMtxFromForwardAndUp(&mtx, facing_dir, sead::Vector3f::ey, pos);
    getActor()->setMtx(mtx);

    if (auto* cc = getActor()->getCharacterController()) {
        facing_dir = sead::Vector3f{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
        uking::act::setCharacterControllerFrontDir(cc, facing_dir);
    }

    mState = 0;
    WaterFloatFreeze::enter_(params);
}

void ForceGetUpWaterFloatFreeze::leave_() {
    WaterFloatFreeze::leave_();
}

void ForceGetUpWaterFloatFreeze::loadParams_() {
    WaterFloatFreeze::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void ForceGetUpWaterFloatFreeze::calc_() {
    if (mState == 2) {
        WaterFloatFreeze::calc_();
        return;
    }

    if (mState == 1) {
        static_cast<ksys::act::WeaponBase*>(getActor())
            ->setVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
        static_cast<ksys::act::WeaponBase*>(getActor())
            ->setAngularVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
        ++mState;
        return;
    }

    mState = 1;
}

}  // namespace uking::action
