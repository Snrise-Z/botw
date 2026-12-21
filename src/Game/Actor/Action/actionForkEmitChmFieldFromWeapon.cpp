#include "Game/Actor/Action/actionForkEmitChmFieldFromWeapon.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkEmitChmFieldFromWeapon::ForkEmitChmFieldFromWeapon(const InitArg& arg)
    : ForkTrgEmitChmFieldBase(arg) {}

ForkEmitChmFieldFromWeapon::~ForkEmitChmFieldFromWeapon() = default;

bool ForkEmitChmFieldFromWeapon::init_(sead::Heap* heap) {
    return ForkTrgEmitChmFieldBase::init_(heap);
}

void ForkEmitChmFieldFromWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkTrgEmitChmFieldBase::enter_(params);
}

void ForkEmitChmFieldFromWeapon::leave_() {
    ForkTrgEmitChmFieldBase::leave_();
}

void ForkEmitChmFieldFromWeapon::loadParams_() {
    ForkTrgEmitChmFieldBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

void ForkEmitChmFieldFromWeapon::calc_() {
    ForkTrgEmitChmFieldBase::calc_();
}

bool ForkEmitChmFieldFromWeapon::getEmitMtx(sead::Matrix34f* mtx) {
    if (!mActor->getASList()->invokeSequenceCallback(0x47, nullptr, *mTargetBone_s, *mSeqBank_s,
                                                     &ksys::as::getASEventForFirstSlot, 0, true))
        return false;

    calcWeaponGroundHitPos(mtx);
    return true;
}

// NON_MATCHING: instruction scheduling and register allocation differ (the multiplies of the
// matrix-vector product and the stores of the two local vectors are interleaved differently), and
// the original leaves out the matrix-vector product in the branch where no weapon is equipped and
// only loads the translation column of the matrix, because the weapon-local tip position it would
// multiply is never initialised on that path. The calls, values and control flow are otherwise
// identical.
void ForkEmitChmFieldFromWeapon::calcWeaponGroundHitPos(sead::Matrix34f* mtx) {
    auto* weapon = uking::ai::getEquippedWeaponByIdx(mActor, 0);

    // The original assumes a weapon is equipped: it leaves the tip position untouched and reads
    // the weapon's transform unconditionally when getEquippedWeaponByIdx returns null. The local
    // holds the tip position in the weapon's local space first and the ray start afterwards.
    sead::Vector3f start;
    if (weapon)
        uking::act::getActorBodyTipInLocal(weapon, &start);

    const sead::Vector3f pos = weapon->getMtx() * start;

    *mtx = mActor->getMtx();

    start.set(pos.x, pos.y + 1.0f, pos.z);
    const sead::Vector3f end(pos.x, pos.y - 1.0f, pos.z);

    sead::Vector3f hit_pos;
    if (uking::act::raycastEntityGroundWithYOffsetActorGroup(start, end, 0, mActor, &hit_pos,
                                                             nullptr, nullptr, 0.0f))
        mtx->setTranslation(hit_pos);
    else
        mtx->setTranslation(end);
}

}  // namespace uking::action
