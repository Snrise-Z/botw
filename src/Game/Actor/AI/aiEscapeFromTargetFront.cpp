#include "Game/Actor/AI/aiEscapeFromTargetFront.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EscapeFromTargetFront::EscapeFromTargetFront(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EscapeFromTargetFront::~EscapeFromTargetFront() = default;

bool EscapeFromTargetFront::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EscapeFromTargetFront::enter_(ksys::act::ai::InlineParamPack* params) {
    mElapsedTime = 0.0f;
    const s32 side = getEscapeSide();
    const auto* target = getEnemyTargetPos(mActor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*target, "TargetPos", -1);
    pack.addInt(side, "RotDir", -1);
    changeChild("回転移動", &pack);
}

void EscapeFromTargetFront::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EscapeFromTargetFront::loadParams_() {
    getStaticParam(&mMaxTime_s, "MaxTime");
    getStaticParam(&mMinTime_s, "MinTime");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mUseCameraFrontByTargetPlayer_s, "UseCameraFrontByTargetPlayer");
}

void EscapeFromTargetFront::getTargetFrontDir(sead::Vector3f* out) const {
    auto* link = getEnemyTargetLink(mActor);
    sead::Vector3f dir;
    if (*mUseCameraFrontByTargetPlayer_s && link && ksys::act::isPlayerProfile(link)) {
        cam::getCameraLookVectorMaybe(&dir);
        dir.y = 0.0f;
        dir.normalize();
    } else {
        getEnemyTargetMtx(mActor)->getBase(dir, 2);
        dir.y = 0.0f;
        dir.normalize();
    }
    *out = dir;
}

// NON_MATCHING: Clang loads both thresholds and uses conditional selection instead of
// branching to separate returns. Both boundary values and unordered comparisons return zero.
s32 EscapeFromTargetFront::getEscapeSide() {
    sead::Vector3f front;
    getTargetFrontDir(&front);
    const auto* target = getEnemyTargetPos(mActor);
    auto dir = mActor->getMtx().getTranslation() - *target;
    dir.y = 0.0f;
    dir.normalize();
    const f32 cross = dir.x * front.z - dir.z * front.x;
    constexpr f32 sin_five_degrees = 0.08715574f;
    if (cross > sin_five_degrees)
        return 1;
    if (cross < -sin_five_degrees)
        return -1;
    return 0;
}

}  // namespace uking::ai
