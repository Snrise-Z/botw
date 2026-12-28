#include "Game/Actor/AI/aiBackAttackEnemyBattle.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

BackAttackEnemyBattle::BackAttackEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

BackAttackEnemyBattle::~BackAttackEnemyBattle() = default;

bool BackAttackEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void BackAttackEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void BackAttackEnemyBattle::leave_() {
    EnemyBattle::leave_();
}

void BackAttackEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mBackAttackAngle_s, "BackAttackAngle");
}

// NON_MATCHING: The negated gravity is stored before normalization rather than held in registers.
bool BackAttackEnemyBattle::isBehindTarget() {
    sead::Vector3f up;
    act::getActorGravity(&up, mActor);
    up = -up;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    const auto* target = getEnemyTargetMtx(mActor);
    sead::Vector3f front;
    target->getBase(front, 2);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();

    auto dir = target->getTranslation() - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    return front.dot(dir) >= sead::Mathf::cos(*mBackAttackAngle_s);
}

}  // namespace uking::ai
