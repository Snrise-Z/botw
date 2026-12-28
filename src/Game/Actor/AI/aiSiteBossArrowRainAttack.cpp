#include "Game/Actor/AI/aiSiteBossArrowRainAttack.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SiteBossArrowRainAttack::SiteBossArrowRainAttack(const InitArg& arg)
    : SiteBossReflectArrowRoot(arg) {}

SiteBossArrowRainAttack::~SiteBossArrowRainAttack() = default;

bool SiteBossArrowRainAttack::init_(sead::Heap* heap) {
    return SiteBossReflectArrowRoot::init_(heap);
}

void SiteBossArrowRainAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossReflectArrowRoot::enter_(params);
}

void SiteBossArrowRainAttack::leave_() {
    SiteBossReflectArrowRoot::leave_();
}

void SiteBossArrowRainAttack::loadParams_() {
    SiteBossReflectArrowRoot::loadParams_();
}

void SiteBossArrowRainAttack::changeToChildDeviceShoot() {
    ksys::act::ai::InlineParamPack pack;
    pack.addBool(true, "IsResetEndTime", -1);
    changeChild("子機発射", &pack);
}

void SiteBossArrowRainAttack::changeToShootArrow() {
    SiteBossReflectArrowRoot::changeToShootArrow();
}

bool SiteBossArrowRainAttack::canContinueShooting() {
    return SiteBossReflectArrowRoot::canContinueShooting();
}

void SiteBossArrowRainAttack::getTargetPos(sead::Vector3f* pos) {
    SiteBossReflectArrowRoot::getTargetPos(pos);
    pos->y -= 0.5f;
}

bool SiteBossArrowRainAttack::isAllArrowsShot() {
    return SiteBossReflectArrowRoot::isAllArrowsShot();
}

f32 SiteBossArrowRainAttack::getChildDeviceSearchAngle() {
    return 15.0f;
}

}  // namespace uking::ai
