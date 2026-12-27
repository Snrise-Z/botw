#include "Game/Actor/Action/actionBulletVertivalRotateOwner.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

BulletVertivalRotateOwner::BulletVertivalRotateOwner(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

BulletVertivalRotateOwner::~BulletVertivalRotateOwner() = default;

bool BulletVertivalRotateOwner::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BulletVertivalRotateOwner::enter_(ksys::act::ai::InlineParamPack*) {
    auto* bullet = sead::DynamicCast<act::Bullet>(mActor);
    if (!bullet) {
        setFailed();
        return;
    }

    const auto pos = bullet->getMtx().getTranslation();
    ksys::act::ActorLinkConstDataAccess owner;
    ksys::act::acquireActor(&bullet->mOwnerLink, &owner);
    auto center = owner.getActorMtx().getTranslation();
    center.y += *mOffsetY_s;
    auto dir = pos - center;
    mRadius = dir.normalize();
    mRotationDirection = 1;
    mAngularSpeed.value = mAngularSpeed.prev_value = 0.0f;
    mApproachSpeed.value = mApproachSpeed.prev_value = 0.0f;

    const f32 side = dir.dot(owner.getActorMtx().getBase(0));
    const auto& up = sead::Vector3f::ey;
    const f32 dot = dir.dot(up);
    const f32 angle = sead::Mathf::atan2(dir.cross(up).length(), dot);
    mAngle = side >= 0.0f ? -angle : angle;
    mFlags.set(Flag::Changeable);
}

void BulletVertivalRotateOwner::leave_() {
    ksys::act::ai::Action::leave_();
}

void BulletVertivalRotateOwner::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotSpdAccRatio_s, "RotSpdAccRatio");
    getStaticParam(&mOffsetY_s, "OffsetY");
}

void BulletVertivalRotateOwner::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
