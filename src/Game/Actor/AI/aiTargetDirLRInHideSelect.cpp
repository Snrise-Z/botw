#include "Game/Actor/AI/aiTargetDirLRInHideSelect.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetDirLRInHideSelect::TargetDirLRInHideSelect(const InitArg& arg) : TargetDirLRSelect(arg) {}

TargetDirLRInHideSelect::~TargetDirLRInHideSelect() = default;

// NON_MATCHING: codegen only. The compiler pairs two of the actor's translation stores into a
// single combined store and assigns the temporaries of the final cross product differently. The
// logic, the order of operations and the result are identical.
u8 TargetDirLRInHideSelect::getTargetDirLR() {
    if (!hasEnemyTarget(mActor))
        return 0xff;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f forward = mActor->getMtx().getBase(2);
    const sead::Vector3f end = forward * 5.0f + actor_pos;

    sead::Vector3f normal;
    if (!uking::act::rayCastSimple(actor_pos, end, nullptr, &normal, nullptr, 1.5f))
        return 0xff;

    const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
    sead::Vector3f dir{target_pos.x - mActor->getMtx().getTranslation().x, 0.0f,
                       target_pos.z - mActor->getMtx().getTranslation().z};
    dir.normalize();
    return normal.x * dir.z - normal.z * dir.x > 0.0f;
}

}  // namespace uking::ai
