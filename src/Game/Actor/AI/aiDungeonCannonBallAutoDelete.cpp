#include "Game/Actor/AI/aiDungeonCannonBallAutoDelete.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonCannonBallAutoDelete::DungeonCannonBallAutoDelete(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DungeonCannonBallAutoDelete::~DungeonCannonBallAutoDelete() = default;

bool DungeonCannonBallAutoDelete::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonCannonBallAutoDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(static_cast<f32>(*mTriggerVelocityKeepTime_s));
    changeChild("通常");
}

void DungeonCannonBallAutoDelete::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler reloads the Z velocity component instead of keeping it live, so the
// multiply/add sequence is scheduled slightly differently.
void DungeonCannonBallAutoDelete::calc_() {
    if (!isCurrentChild("通常"))
        return;

    const sead::Vector3f& velocity = mActor->getVelocity();
    const f32 speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.y * velocity.y +
                                        velocity.z * velocity.z);
    if (speed >= *mTriggerVelocity_s)
        mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon())
        changeChild("消滅");
}

void DungeonCannonBallAutoDelete::loadParams_() {
    getStaticParam(&mTriggerVelocityKeepTime_s, "TriggerVelocityKeepTime");
    getStaticParam(&mTriggerVelocity_s, "TriggerVelocity");
}

}  // namespace uking::ai
