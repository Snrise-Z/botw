#include "Game/Actor/AI/aiTargetHeightAreaSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetHeightAreaSelect::TargetHeightAreaSelect(const InitArg& arg) : TargetInAreaSelect(arg) {}

TargetHeightAreaSelect::~TargetHeightAreaSelect() = default;

bool TargetHeightAreaSelect::init_(sead::Heap* heap) {
    return TargetInAreaSelect::init_(heap);
}

void TargetHeightAreaSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetInAreaSelect::enter_(params);
}

void TargetHeightAreaSelect::calc_() {
    TargetInAreaSelect::calc_();
}

void TargetHeightAreaSelect::leave_() {
    TargetInAreaSelect::leave_();
}

void TargetHeightAreaSelect::loadParams_() {
    TargetInAreaSelect::loadParams_();
    getStaticParam(&mHeight_s, "Height");
}

// NON_MATCHING: Clang normalizes the raycast result after destroying the accessor and
// shares the return path with the missing-link case.
bool TargetHeightAreaSelect::isTargetInArea() const {
    auto* link = getEnemyTargetLink(mActor);
    if (!link)
        return false;

    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(link, &target);
    if (uking::act::isBgGroundHitFromAccess(target))
        return true;

    sead::Vector3f pos;
    target.getActorMtx().getTranslation(pos);
    if (ksys::act::acc::getVelocity(target).y <= 0.0f) {
        const auto down = -sead::Vector3f::ey;
        return uking::act::raycastBgAlongDirMaybe(*mHeight_s, &pos, pos, down);
    }
    return false;
}

}  // namespace uking::ai
