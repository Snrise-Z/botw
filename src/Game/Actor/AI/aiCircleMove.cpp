#include "Game/Actor/AI/aiCircleMove.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CircleMove::CircleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CircleMove::~CircleMove() = default;

bool CircleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void CircleMove::changeToMoveAwayChild() {
    sead::Vector3f pos;
    calcNearestPosOnCircle(&pos);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("遠ざかり", &pack);
}

void CircleMove::calcNearestPosOnCircle(sead::Vector3f* pos) {
    if (!pos)
        return;

    sead::Vector3f center;
    getCenterPos(&center);
    auto dir = mActor->getMtx().getTranslation() - center;
    dir.y = 0.0f;
    if (dir.length() > 0.0f) {
        dir.normalize();
    } else {
        // At the center use the actor's heading, or world forward if it is vertical.
        mActor->getMtx().getBase(dir, 2);
        dir.normalize();
        if (sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z) > 0.0f) {
            dir.y = 0.0f;
            dir.normalize();
        } else {
            dir.set(0.0f, 0.0f, 1.0f);
        }
    }
    *pos = center + dir * getCircleRadius();
}

void CircleMove::calcCirclePos(f32 angle, f32 radius, sead::Vector3f* pos) {
    if (!pos)
        return;

    getCenterPos(pos);
    pos->x += sead::Mathf::sin(angle) * radius;
    pos->z += sead::Mathf::cos(angle) * radius;
}

void CircleMove::changeToMoveChild(sead::Vector3f* pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*pos, "TargetPos", -1);
    changeChild("移動", &pack);
}

f32 CircleMove::getCircleRadius() {
    return *mRadius_s;
}

void CircleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CircleMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
}

}  // namespace uking::ai
