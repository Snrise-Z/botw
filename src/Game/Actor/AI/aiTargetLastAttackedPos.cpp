#include "Game/Actor/AI/aiTargetLastAttackedPos.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetLastAttackedPos::TargetLastAttackedPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastAttackedPos::~TargetLastAttackedPos() = default;

bool TargetLastAttackedPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastAttackedPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastAttackedPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastAttackedPos::leave_() {
    TargetActorPos::leave_();
}

void TargetLastAttackedPos::loadParams_() {
    TargetActorPos::loadParams_();
}

// NON_MATCHING: codegen only. The compiler places the offset branch inline in the main flow and
// keeps the actor position in floating-point registers, while the original places that branch out
// of line and keeps both vectors in general-purpose registers; the calls, the conditions and the
// stored values are identical.
void TargetLastAttackedPos::getTargetPos(sead::Vector3f* pos) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy) {
        pos->set(0.0f, 0.0f, 0.0f);
        return;
    }

    if (!enemy->mInterestTargetOffsetEnabled) {
        enemy->mInterestTargetMtx.getTranslation(*pos);
        return;
    }

    const sead::Vector3f translation = mActor->getMtx().getTranslation();

    if (enemy->mInterestTargetOffset.x != 0.0f || enemy->mInterestTargetOffset.z != 0.0f) {
        pos->x = translation.x - enemy->mInterestTargetOffset.x * 2.0f;
        pos->y = translation.y - enemy->mInterestTargetOffset.y * 2.0f;
        pos->z = translation.z - enemy->mInterestTargetOffset.z * 2.0f;
        return;
    }

    sead::Vector3f dir;
    enemy->mInterestTargetMtx.getBase(dir, 2);
    dir.normalize();
    if (dir.x != 0.0f || dir.z != 0.0f) {
        pos->x = translation.x - dir.x * 5.0f;
        pos->y = translation.y - dir.y * 5.0f;
        pos->z = translation.z - dir.z * 5.0f;
        return;
    }

    *pos = mActor->getMtx() * sead::Vector3f(0.0f, 0.0f, 5.0f);
}

}  // namespace uking::ai
