#include "Game/Actor/AI/aiEnemyTargetInAreaSelect.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

EnemyTargetInAreaSelect::EnemyTargetInAreaSelect(const InitArg& arg) : TargetInAreaSelect(arg) {}

EnemyTargetInAreaSelect::~EnemyTargetInAreaSelect() = default;

bool EnemyTargetInAreaSelect::init_(sead::Heap* heap) {
    return TargetInAreaSelect::init_(heap);
}

void EnemyTargetInAreaSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetInAreaSelect::enter_(params);
}

void EnemyTargetInAreaSelect::calc_() {
    TargetInAreaSelect::calc_();
}

void EnemyTargetInAreaSelect::leave_() {
    TargetInAreaSelect::leave_();
}

void EnemyTargetInAreaSelect::loadParams_() {
    TargetInAreaSelect::loadParams_();
    getStaticParam(&mLengthXZ_s, "LengthXZ");
    getStaticParam(&mLengthMaxY_s, "LengthMaxY");
    getStaticParam(&mLengthMinY_s, "LengthMinY");
    getStaticParam(&mCentOffset_s, "CentOffset");
}

// NON_MATCHING: codegen only. The compiler here materialises the Y range test as a conditional
// select and evaluates the offset vector's components in a different order; the original branches
// on the same comparisons. The tested condition and the calls are identical.
bool EnemyTargetInAreaSelect::isTargetInArea() const {
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return false;

    const sead::Matrix34f& target_mtx = accessor.getActorMtx();
    const sead::Vector3f target_pos = target_mtx.getTranslation();
    const sead::Vector3f center = mActor->getMtx() * *mCentOffset_s;
    const sead::Vector3f diff = target_pos - center;

    if (*mLengthXZ_s > 0.0f) {
        if (sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z) >= *mLengthXZ_s)
            return false;
    }

    if (*mLengthMaxY_s > *mLengthMinY_s) {
        if (diff.y < *mLengthMaxY_s && diff.y > *mLengthMinY_s)
            return true;
    } else {
        return true;
    }

    return false;
}

}  // namespace uking::ai
