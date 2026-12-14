#include "Game/Actor/AI/aiMoveLOSFeedback.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

MoveLOSFeedback::MoveLOSFeedback(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MoveLOSFeedback::~MoveLOSFeedback() = default;

bool MoveLOSFeedback::init_(sead::Heap* heap) {
    mTimer.reset(0.0f);
    return ksys::act::ai::Ai::init_(heap);
}

void MoveLOSFeedback::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.value = mTimer.previous_value = 0.0f;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

void MoveLOSFeedback::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoveLOSFeedback::calc_() {
    if (isFinished() || isFailed())
        return;

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("移動")) {
            mTimer.value = mTimer.previous_value = *mFramesCooldownFeedback_s;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("移動", &pack);
            return;
        }

        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!isCurrentChild("移動"))
        return;

    ksys::phys::NavMeshCharacter* nav_mesh = getActor()->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    if (mTimer.value <= sead::Mathf::epsilon()) {
        sead::Vector3f hit_pos;
        if (uking::act::checkNavMeshLineOfSightFromPos(&hit_pos, nav_mesh, nav_mesh->getPosition(),
                                                       *mLOSCheckLength_s, 10.0f))
            return;

        changeToCollideChild(hit_pos);
        return;
    }

    mTimer.update();
}

void MoveLOSFeedback::changeToCollideChild(const sead::Vector3f& hit_pos) {
    if (isCurrentChild("衝突"))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addVec3(hit_pos, "HitPos", -1);
    changeChild("衝突", &pack);
}

void MoveLOSFeedback::loadParams_() {
    getStaticParam(&mFramesCooldownFeedback_s, "FramesCooldownFeedback");
    getStaticParam(&mLOSCheckLength_s, "LOSCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
