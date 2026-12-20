#include "Game/Actor/Action/actionGuard.h"

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

Guard::Guard(const InitArg& arg) : KnockBackHitImpactForce(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
Guard::~Guard() {
    asm("");
}

// NON_MATCHING: pure codegen difference. The gravity vector is spilled to and reloaded from the
// stack instead of staying in registers, the components of the copied direction vectors are
// stored in pairs instead of one at a time, the values are allocated to different
// floating-point registers and two products are added in the opposite operand order. The calls,
// conditions and stored values are identical.
void Guard::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::phys::CharacterController* controller = mActor->getCharacterController();
    if (!controller)
        return;

    KnockBackHitImpactForce::enter_(params);

    // The guard is pushed back along the direction the blocked hit came from, projected onto the
    // plane the actor moves on. Unless the hit was recorded, the actor's forward direction is
    // used.
    sead::Vector3f impact_dir;
    uking::act::SensorAttackInfo* info = nullptr;
    if (uking::act::hasSensorAttackInfo(mActor)) {
        info = uking::act::getCurrentDamageAttackInfo(mActor);
        if (info != nullptr && !info->hasAttackType(0x8)) {
            if (ksys::act::isBulletProfile(&info->mDamageSourceLink)) {
                // A bullet pushes the actor back along its flight direction, as long as the
                // bullet is moving horizontally.
                impact_dir = info->mLinearVelocity;
                if (impact_dir.z != 0.0f || impact_dir.x != 0.0f) {
                    impact_dir.y = 0.0f;
                    impact_dir = -impact_dir;
                    sead::Vector3f up = controller->mGravity;
                    const f32 gravity_length = up.length();
                    up = -up;
                    if (gravity_length > 0.0f)
                        up *= 1.0f / gravity_length;
                    if (gravity_length < sead::Mathf::epsilon())
                        up = sead::Vector3f::ey;
                    ksys::util::projectOnPlane(&impact_dir, impact_dir, up);
                    impact_dir.normalize();
                } else {
                    impact_dir = mActor->getMtx().getBase(2);
                }
            } else {
                impact_dir = info->mMtx.getTranslation() - mActor->getMtx().getTranslation();
                sead::Vector3f up = controller->mGravity;
                const f32 gravity_length = up.length();
                up = -up;
                if (gravity_length > 0.0f)
                    up *= 1.0f / gravity_length;
                if (gravity_length < sead::Mathf::epsilon())
                    up = sead::Vector3f::ey;
                ksys::util::projectOnPlane(&impact_dir, impact_dir, up);
                impact_dir.normalize();
            }
        } else {
            impact_dir = mActor->getMtx().getBase(2);
        }
    } else {
        impact_dir = mActor->getMtx().getBase(2);
    }

    // Tell the animation how far above the actor the blocked hit landed.
    const f32 hit_height =
        info != nullptr ? info->mPosition.y - mActor->getMtx().getTranslation().y : 0.0f;
    mActor->getASList()->setObjectValue(0x10, 0, hit_height);

    playGuardShockAS();

    mImpactDir = impact_dir;

    // Rotate the actor towards the impact direction with an angular velocity that is
    // proportional to the angle between the two directions.
    sead::Vector3f front_dir = mActor->getMtx().getBase(2);
    front_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, impact_dir, sead::Vector3f::ey);
    controller->setAngularVelocity(axis * (angle * *mRotSubsAngRate_s * 30.0f));

    mFlags.set(Flag::Changeable);
}

bool Guard::isChangeable() const {
    return true;
}

void Guard::calc_() {
    if (auto* controller = mActor->getCharacterController()) {
        uking::act::dampCharacterControllerAngularVelocity(controller, 0.8f);
        KnockBackHitImpactForce::calc_();
    }
}

void Guard::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

void Guard::playGuardShockAS() {
    playAS("GuardShock", false, 0, 0, -1.0f);
}

}  // namespace uking::action
