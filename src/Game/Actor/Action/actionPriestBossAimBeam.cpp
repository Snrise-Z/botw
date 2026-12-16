#include "Game/Actor/Action/actionPriestBossAimBeam.h"

#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::action {

PriestBossAimBeam::PriestBossAimBeam(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PriestBossAimBeam::~PriestBossAimBeam() = default;

bool PriestBossAimBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PriestBossAimBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    startAimBeam("");
    mIsAimTargetReached = false;
}

void PriestBossAimBeam::leave_() {
    endAimBeam();
}

void PriestBossAimBeam::loadParams_() {
    getStaticParam(&mAimLockFrame_s, "AimLockFrame");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationTime_s, "FluctuationTime");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mAimMaxLength_s, "AimMaxLength");
    getStaticParam(&mAimOffToTarget_s, "AimOffToTarget");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mNodeOffset_s, "NodeOffset");
    getDynamicParam(&mAimTargetPos_d, "AimTargetPos");
}

void PriestBossAimBeam::calc_() {
    if (mAimBeamState.hasAimTimeElapsed()) {
        mAimBeamState.end("Target_End");
        setFinished();
        return;
    }

    calcAimTarget();
}

void PriestBossAimBeam::startAimBeam(const char* beamEffectName) {
    mAimBeamState.init(mActor, "Target", "Laser", beamEffectName, "BeamSightSearch",
                       "BeamSightLocking", "BeamSightLocked", *mFluctuationRange_s,
                       *mFluctuationSpan_s, *mFluctuationTime_s, *mTargetOffsetY_s,
                       *mAimTargetPos_d, mNodeName_s, *mNodeOffset_s);
    // The beam stays locked onto its target for AimLockFrame frames.
    const int aim_lock_frame = *mAimLockFrame_s;
    mAimBeamActive = true;
    mAimBeamState.setAimTime(aim_lock_frame);
}

void PriestBossAimBeam::updateAimBeam(const sead::Vector3f& pos) {
    if (mAimBeamActive)
        mAimBeamState.update(pos);
}

void PriestBossAimBeam::endAimBeam() {
    if (mAimBeamActive) {
        uking::act::fadeBeamXLinks(&mAimBeamState);
        mAimBeamActive = false;
    }
}

// NON_MATCHING: clang keeps the Head bone matrix in memory and reloads its rows for the final
// transform instead of holding them in registers across the direction normalisation, schedules the
// loads differently as a result, and allocates a 16-byte larger stack frame. The values that are
// computed and the control flow are identical.
void PriestBossAimBeam::calcAimTarget() {
    // The aim direction is derived in the local space of the Head bone so that it follows the
    // boss's head, and the resulting aim point is transformed back to world space.
    sead::Matrix34f mtx = sead::Matrix34f::zero;
    mActor->getBoneWorldMatrix(&mtx, "Head");

    const sead::Vector3f startPos = mtx.getTranslation();

    sead::Matrix34f invMtx;
    invMtx.setInverse(mtx);

    sead::Vector3f dir = invMtx * (*mAimTargetPos_d);
    dir.normalize();
    const sead::Vector3f endPos = mtx * (dir * (*mAimMaxLength_s));

    // Stop the beam at the first obstacle between the head and the aim point.
    sead::Vector3f pos;
    if (!raycastBeam(startPos, endPos, &pos))
        pos = endPos;

    if (*mAimOffToTarget_s) {
        if ((pos - uking::act::getPlayerPosition()).length() < 5.0f) {
            mIsAimTargetReached = true;
        } else if (!mIsAimTargetReached) {
            // Until the aim point gets close to the player, aim at the head itself.
            sead::Vector3f headPos = sead::Vector3f::zero;
            sead::Matrix34f headMtx = sead::Matrix34f::zero;
            if (mActor->getBoneWorldMatrix(&headMtx, "Head"))
                headPos = headMtx.getTranslation();
            pos = headPos;
        }
    }

    updateAimBeam(pos);
}

bool PriestBossAimBeam::raycastBeam(const sead::Vector3f& start, const sead::Vector3f& end,
                                    sead::Vector3f* hitPos) {
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityPlayer);
    query.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);

    bool hit = false;
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        if (hitPos)
            query.getHitPosition(hitPos);
        hit = true;
    }
    return hit;
}

}  // namespace uking::action
