#include "Game/Actor/AI/aiAmbushableWeaponShoot.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"

namespace uking::ai {

AmbushableWeaponShoot::AmbushableWeaponShoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AmbushableWeaponShoot::~AmbushableWeaponShoot() = default;

bool AmbushableWeaponShoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AmbushableWeaponShoot::enter_(ksys::act::ai::InlineParamPack*) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("投擲", &pack);
}

void AmbushableWeaponShoot::calc_() {
    if (!isCurrentChild("投擲"))
        return;

    if (auto* target = mActor->getRigidBodyByName(act::getStr_Tgt().cstr()))
        target->setScale(mActor->getScale().x * 1.5f);
    if (act::hasSensorAttackOfType(mActor))
        changeToInterceptChild();
}

void AmbushableWeaponShoot::changeToInterceptChild() {
    auto* actor = mActor;
    auto* info = act::getSensorAttackInfo(actor, 0);
    ksys::act::ai::InlineParamPack pack;
    if (info) {
        auto dir = info->mNormal;
        if (dir.y < 0.0f)
            dir.y = -dir.y;
        pack.addVec3(dir, "TargetDir", -1);
        const f32 power = info->mAttackVelocity.length() * 0.15f;
        pack.addFloat(sead::Mathf::clamp(power, 1.0f, 50.0f), "Power", -1);
    } else {
        auto dir = actor->getVelocity();
        dir.normalize();
        dir.set(-dir.z, -dir.y, dir.x);
        pack.addVec3(dir, "TargetDir", -1);
        pack.addFloat(100.0f, "Power", -1);
    }
    changeChild("迎撃", &pack);
}

void AmbushableWeaponShoot::leave_() {
    if (auto* target = mActor->getRigidBodyByName(act::getStr_Tgt().cstr()))
        target->setScale(mActor->getScale().x);
}

void AmbushableWeaponShoot::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
