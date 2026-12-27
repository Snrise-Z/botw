#include "Game/Actor/Horse/Action/actionHorseSwim.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

inline void updateNavMeshSpeed(ksys::phys::NavMeshCharacter* nav, const act::HorseBase* horse) {
    const f32 limit = horse->mSwimSpeed;
    if (!(nav->mCharacter->mController->mMaxSpeed > limit)) {
        const f32 speed = sead::Mathf::abs(limit) > sead::Mathf::maxNumber() ?
                              ksys::phys::NavMeshCharacterParam::cDefaultLimit :
                              limit;
        const auto lock = sead::makeScopedLock(nav->mCS);
        nav->mMaxSpeed = speed;
        nav->mFlags.fetchOr(0x800);
    }

    const f32 speed = horse->mSwimSpeed;
    if (!(sead::Mathf::abs(speed) > sead::Mathf::maxNumber() || speed < 0.0f ||
          sead::Mathf::isNan(speed))) {
        const auto lock = sead::makeScopedLock(nav->mCS);
        nav->mDesiredSpeed = speed;
        nav->mFlags.fetchOr(0x400);
    }
    nav->mCharacter->mController->mSpeed = ksys::phys::NavMeshCharacterParam::cDefaultLimit;
}

inline void turnTowards(sead::Vector3f* direction, const sead::Vector3f& current, f32 max_angle) {
    const f32 dot = direction->dot(current);
    if (dot + 1.0f <= sead::Mathf::epsilon())
        return;

    const auto axis = current.cross(*direction);
    const f32 cos_angle = sead::Mathf::cos(max_angle);
    f32 scale;
    f32 ratio;
    if (cos_angle > dot) {
        scale = sead::Mathf::sqrt(2.0f * (cos_angle + 1.0f));
        ratio =
            (1.0f / scale) * (sead::Mathf::sin(max_angle) / sead::Mathf::sqrt(1.0f - dot * dot));
    } else {
        scale = sead::Mathf::sqrt(2.0f * (dot + 1.0f));
        ratio = 1.0f / scale;
    }
    sead::Quatf rotation;
    rotation.set(scale * 0.5f, axis.x * ratio, axis.y * ratio, axis.z * ratio);
    direction->setRotated(rotation, current);
    direction->normalize();
}

}  // namespace

HorseSwim::HorseSwim(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseSwim::~HorseSwim() = default;

bool HorseSwim::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: The speed validity checks are combined and the masked ride state is not spilled.
void HorseSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* horse = sead::DynamicCast<act::HorseBase>(mActor);
    auto* cc = mActor->getCharacterController();
    auto* nav = mActor->getNavMeshCharacter();
    auto* rideable = mActor->getRideable();
    if (!horse || !cc || !nav || !rideable) {
        setFailed();
        return;
    }

    updateNavMeshSpeed(nav, horse);
    nav->setGoalDistanceTolerance(nav->getSearchRadius() * nav->getSearchRadiusScale());
    rideable->mASController.requestAS(act::cASNameRideableSwim, false);
    auto& link = rideable->getProcLink();
    if ((link.mRideState & 0xff) != 3) {
        act::disableRideAttentionClients(&link);
        link.mRideState = 0x200;
    }
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->reset();
}

// NON_MATCHING: The masked ride state stays in a register instead of being spilled to the stack.
void HorseSwim::leave_() {
    if (auto* rideable = mActor->getRideable()) {
        auto& link = rideable->getProcLink();
        if ((link.mRideState & 0xff) != 3) {
            act::enableRideAttentionClients(&link);
            link.mRideState &= ~0x200u;
        }
        rideable->mASController.clearRequestedAS(false);
    }
}

void HorseSwim::loadParams_() {}

// NON_MATCHING: Combined speed checks, split steering loads and different dot/cross registers.
void HorseSwim::calc_() {
    auto* horse = sead::DynamicCast<act::HorseBase>(mActor);
    auto* cc = mActor->getCharacterController();
    auto* nav = mActor->getNavMeshCharacter();
    auto* rideable = mActor->getRideable();
    if (!horse || !cc || !nav || !rideable) {
        setFailed();
        return;
    }

    horse->mFlags |= 0x40;
    if (horse->isWaterShallowEnough()) {
        setFinished();
        return;
    }

    updateNavMeshSpeed(nav, horse);
    sead::Vector3f direction;
    if (nav->getState() == 1) {
        // The original synchronizes separately before taking the direction snapshot.
        nav->mCS.lock();
        nav->mCS.unlock();
        const auto lock = sead::makeScopedLock(nav->mCS);
        direction = nav->getMoveDir();
    } else {
        // The controller's move velocity is assumed to be finite; only zero uses the fallback.
        const f32 speed = cc->mMoveVelocity.length();
        if (speed > 0.0f)
            direction.setScale(cc->mMoveVelocity, 1.0f / speed);
        if (speed == 0.0f)
            direction = cc->mVelocity;
    }

    const f32 max_angle = horse->mSwimTurnSpeed * ksys::VFR::instance()->getRawDeltaTime();
    turnTowards(&direction, cc->mVelocity, max_angle);
    const f32 speed = horse->mSwimSpeed;
    const f32 forward_speed = sead::Mathf::clampMin(speed * direction.dot(cc->mVelocity), 0.0f);
    const f32 scale = sead::Mathf::clamp(forward_speed / speed, 0.0f, 1.0f);
    cc->updateVelocity(direction);
    cc->setRequestedVelocity(direction);
    cc->setSpeed(speed);
    cc->setSpeedScale(scale);
    cc->setVelocityScale(0.0f);
}

}  // namespace uking::action
