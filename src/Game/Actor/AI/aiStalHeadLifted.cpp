#include "Game/Actor/AI/aiStalHeadLifted.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

StalHeadLifted::StalHeadLifted(const InitArg& arg) : Lifted(arg) {}

StalHeadLifted::~StalHeadLifted() = default;

bool StalHeadLifted::init_(sead::Heap* heap) {
    return Lifted::init_(heap);
}

void StalHeadLifted::enter_(ksys::act::ai::InlineParamPack* params) {
    Lifted::enter_(params);
}

void StalHeadLifted::calc_() {
    Lifted::calc_();

    // If the actor is picked up by the player, run away in the configured direction.
    if (isCurrentChild("所持") && checkASTriggerEvent(mActor, 71, nullptr, 0, 0)) {
        sead::Vector3f dir = *mEscapeDir_s;
        dir.normalize();
        dir *= *mEscapeSpeed_s;
        changeToFleeChild(dir * static_cast<f32>(ksys::act::getLiftableThrownMass(mActor)), false);
        return;
    }

    ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走"))
            setFinished();
    }
}

// NON_MATCHING: the original compiler duplicated the parameter setup for the zero direction and
// the non-zero direction (in which the direction is normalized) into two branches, while this
// build keeps a single path that skips the square root when the direction is zero. The logic and
// every call are identical.
void StalHeadLifted::changeToFleeChild(const sead::Vector3f& direction, bool is_shoot_by_player) {
    ksys::act::ai::InlineParamPack params;

    // "Power" is the length of the target direction, "TargetDir" the normalized direction.
    sead::Vector3f target_dir = direction;
    const f32 power = target_dir.normalize();

    params.addFloat(power, "Power", -1);
    params.addVec3(target_dir, "TargetDir", -1);
    params.addBool(is_shoot_by_player, "IsShootByPlayer", -1);

    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
    changeChild("逃走", &params);
}

void StalHeadLifted::leave_() {
    Lifted::leave_();
}

void StalHeadLifted::loadParams_() {
    Lifted::loadParams_();
    getStaticParam(&mEscapeSpeed_s, "EscapeSpeed");
    getStaticParam(&mEscapeDir_s, "EscapeDir");
}

}  // namespace uking::ai
