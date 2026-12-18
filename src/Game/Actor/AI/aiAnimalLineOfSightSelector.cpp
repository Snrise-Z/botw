#include "Game/Actor/AI/aiAnimalLineOfSightSelector.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {

/// Clamps @a gear to the range [@a min_gear, @a max_gear].
s32 clampGear(s32 gear, s32 min_gear, s32 max_gear) {
    return static_cast<s32>(sead::MathCalcCommon<f64>::clamp(gear, min_gear, max_gear));
}

}  // namespace

AnimalLineOfSightSelector::AnimalLineOfSightSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalLineOfSightSelector::~AnimalLineOfSightSelector() = default;

bool AnimalLineOfSightSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler keeps the two gear-speed lookup indices in registers instead of
// spilling them to the stack, which lets it fold the gear offset into the address computation;
// the lookup itself, the clamped gear type and the surrounding control flow are identical.
void AnimalLineOfSightSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    auto* rideable = mActor->getRideableUnchecked();
    auto* cc = mActor->getCharacterController();
    if (!nav_mesh) {
        setFailed();
        return;
    }
    if (!rideable) {
        setFailed();
        return;
    }
    if (!cc) {
        setFailed();
        return;
    }

    mIsGearUpRestricted = true;
    mGearUpRestrictionTimer.reset(*mGearUpRestrictionFrames_s);

    const sead::Vector3f dir = cc->mVelocity;

    // Use the highest gear from the start gear down to the minimum gear from which the target is
    // visible.
    s32 gear = *mStartGear_s;
    while (gear > *mMinGear_s) {
        const f32 length =
            rideable->getGearSpeed(sead::Mathi::clampMin(gear, 1), rideable->mGearType).x *
            rideable->mBasePlayRate;
        if (uking::act::checkNavMeshLineOfSightFromPos(nullptr, nav_mesh, dir, length, 10.0f))
            break;
        --gear;
    }

    switch (gear) {
    case 1:
        changeChild("Gear1", params);
        break;
    case 2:
        changeChild("Gear2", params);
        break;
    case 3:
        changeChild("Gear3", params);
        break;
    case 4:
        changeChild("Gear4", params);
        break;
    default:
        changeChild("Gear1", params);
        setFailed();
        gear = 1;
        break;
    }
    mGear = gear;
}

// NON_MATCHING: the compiler keeps the two gear-speed lookup indices in registers instead of
// spilling them to the stack and clamps the gear type with a conditional select instead of a
// branch; the lookups, the clamped gear type and the surrounding control flow are identical.
void AnimalLineOfSightSelector::calc_() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    auto* rideable = mActor->getRideableUnchecked();
    auto* cc = mActor->getCharacterController();
    if (!nav_mesh) {
        setFailed();
        return;
    }
    if (!rideable) {
        setFailed();
        return;
    }
    if (!cc) {
        setFailed();
        return;
    }

    if (mIsGearUpRestricted) {
        mGearUpRestrictionTimer.update();
        if (mGearUpRestrictionTimer.value <= sead::Mathf::epsilon())
            mIsGearUpRestricted = false;
    }

    const sead::Vector3f dir = cc->mVelocity;

    const f32 length =
        rideable->getGearSpeed(mGear, rideable->mGearType).x * rideable->mBasePlayRate;
    if (!uking::act::checkNavMeshLineOfSightFromPos(nullptr, nav_mesh, dir, length, 10.0f)) {
        gearDown();
    } else if (!mIsGearUpRestricted) {
        const f32 next_length =
            rideable->getGearSpeed(mGear + 1, rideable->mGearType).x * rideable->mBasePlayRate;
        if (uking::act::checkNavMeshLineOfSightFromPos(nullptr, nav_mesh, dir, next_length, 10.0f))
            gearUp();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    }
}

// NON_MATCHING: the compiler assigns the candidate gear and the gear limit that are compared by
// clamp() to swapped floating-point temporaries; the comparisons, the clamp result and the
// follow-up calls are identical.
void AnimalLineOfSightSelector::gearDown() {
    const s32 gear = clampGear(mGear - 1, *mMinGear_s, *mMaxGear_s);
    if (gear == mGear)
        return;

    if (auto* wolf_link = sead::DynamicCast<uking::act::WolfLink>(mActor))
        wolf_link->mFlags.setBit(8);

    mGear = gear;
    changeToGearChild(gear);
}

// NON_MATCHING: the compiler assigns the candidate gear and the gear limit that are compared by
// clamp() to swapped floating-point temporaries; the comparisons, the clamp result and the
// follow-up calls are identical.
void AnimalLineOfSightSelector::gearUp() {
    const s32 gear = clampGear(mGear + 1, *mMinGear_s, *mMaxGear_s);
    if (gear == mGear)
        return;

    // The gear is only allowed to be raised freely again once the highest gear has been reached.
    if (gear == *mMaxGear_s) {
        if (auto* wolf_link = sead::DynamicCast<uking::act::WolfLink>(mActor))
            wolf_link->mFlags.resetBit(8);
    }

    mGear = gear;
    changeToGearChild(gear);
}

void AnimalLineOfSightSelector::changeToGearChild(s32 gear) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);

    switch (gear) {
    case 1:
        changeChild("Gear1", &params);
        break;
    case 2:
        changeChild("Gear2", &params);
        break;
    case 3:
        changeChild("Gear3", &params);
        break;
    case 4:
        changeChild("Gear4", &params);
        break;
    }

    mIsGearUpRestricted = true;
    mGearUpRestrictionTimer.reset(*mGearUpRestrictionFrames_s);
}

void AnimalLineOfSightSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalLineOfSightSelector::loadParams_() {
    getStaticParam(&mStartGear_s, "StartGear");
    getStaticParam(&mMinGear_s, "MinGear");
    getStaticParam(&mMaxGear_s, "MaxGear");
    getStaticParam(&mGearUpRestrictionFrames_s, "GearUpRestrictionFrames");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
