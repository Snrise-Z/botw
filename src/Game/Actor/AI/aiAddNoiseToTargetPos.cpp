#include "Game/Actor/AI/aiAddNoiseToTargetPos.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

AddNoiseToTargetPos::AddNoiseToTargetPos(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AddNoiseToTargetPos::~AddNoiseToTargetPos() = default;

bool AddNoiseToTargetPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AddNoiseToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void AddNoiseToTargetPos::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!*mIsUpdateEveryFrame_s)
        return;

    sead::Vector3f pos;
    calcTargetPosWithNoise(&pos, mTargetPos_d, &mNoiseOffset);
    child->setDynamicParam(pos, "TargetPos");
}

void AddNoiseToTargetPos::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AddNoiseToTargetPos::calcTargetPosWithNoise(sead::Vector3f* out,
                                                 const sead::Vector3f* target_pos,
                                                 const sead::Vector3f* noise_offset) const {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();

    // Keep the noised target position in front of the actor: if the noise offset would move it
    // behind the actor, only the component perpendicular to the direction to the target is kept.
    sead::Vector3f dir = *target_pos;
    dir -= pos;
    dir.normalize();

    const sead::Vector3f noised_pos = *target_pos + *noise_offset;
    const sead::Vector3f offset = noised_pos - pos;
    if (offset.dot(dir) < 0.0f) {
        sead::Vector3f projected;
        ksys::util::projectOnPlane(&projected, offset, dir);
        *out = pos + projected;
        return;
    }

    *out = noised_pos;
}

void AddNoiseToTargetPos::loadParams_() {
    getStaticParam(&mRandYMin_s, "RandYMin");
    getStaticParam(&mRandYMax_s, "RandYMax");
    getStaticParam(&mRandLeftMax_s, "RandLeftMax");
    getStaticParam(&mRandRightMax_s, "RandRightMax");
    getStaticParam(&mRandDistMin_s, "RandDistMin");
    getStaticParam(&mRandDistMax_s, "RandDistMax");
    getStaticParam(&mIsUpdateEveryFrame_s, "IsUpdateEveryFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
