#include "Game/UI/uiDungeonMapState.h"

#include <prim/seadSafeString.h>
#include "Game/UI/uiManager.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ui {

SEAD_SINGLETON_DISPOSER_IMPL(DungeonMapState)

// NON_MATCHING: codegen only. The compiler holds the value vtable and the actor-link vtable in
// different registers and computes the critical section address differently; the member
// destruction order and all calls are identical.
DungeonMapState::~DungeonMapState() = default;

// NON_MATCHING: codegen only. The compiler groups the assigned-actor pair (-1, -1) and the
// following zeroed field into one store pair in the original, but emits them as separate stores
// here (one extra store per entry). The set of stored values and the dead stores are identical.
DungeonMapState::FloorEntryArray::FloorEntryArray() = default;

DungeonMapState::FloorEntryArray::~FloorEntryArray() = default;

// NON_MATCHING: codegen only. The constant 1 used by the floor number and gear direction stores
// is materialised after the first store instead of before it (instruction scheduling).
void DungeonMapState::initEntryRegions(s32 selected_floor) {
    mFloorNumber4 = -1;
    mSelectedFloor = selected_floor;
    mFloorNumber0 = 0;
    mFloorNumber1 = 0;
    mFloorNumber2 = 1;
    mFloorNumber3 = 0;

    mAngleInitFlags[0] = 0;
    mAngleInitFlags[1] = 0;
    mAngleInitFlags[2] = 0;

    mInitialAngles[0] = 0;
    mInitialAngles[1] = 0;
    mInitialAngles[2] = 0;

    mAngleValues0[0] = -1;
    mAngleValues0[1] = -1;
    mAngleValues0[2] = -1;
    mAngleValues1[0] = -1;
    mAngleValues1[1] = -1;
    mAngleValues1[2] = -1;

    const bool is_final_trial = ksys::gdt::getFlag_Used_App_FinalTrial();
    mGearDirectionState = is_final_trial ? 2 : 1;
    mGearDirection = is_final_trial ? 1 : -1;

    for (s32 floor = 0; floor != 3; ++floor) {
        for (s32 i = 0; i != 10; ++i)
            mFloorEntries[floor].mEntries[i].mType = floor + 2;
    }

    if (ksys::aoc::Manager::instance()->hasAoc3() &&
        ksys::gdt::getFlag_BalladOfHeroes_Activated() &&
        static_cast<u32>(uking::ui::Manager::instance()->mState) < 4 &&
        ksys::evt::Manager::instance() && ksys::evt::Manager::instance()->getEventFlowMgr() &&
        !mDemoEventFlow) {
        mDemoEventFlow =
            ksys::evt::Manager::instance()->getEventFlowMgr()->loadSimple("Demo616_0", "Demo616_0");
    }
}

void DungeonMapState::clearFloorEntriesAndUnloadDemoFlow() {
    clearDungeonMapFloorEntries(this);

    if (ksys::aoc::Manager::instance()->hasAoc3() &&
        ksys::gdt::getFlag_BalladOfHeroes_Activated() &&
        static_cast<u32>(uking::ui::Manager::instance()->mState) < 4 && mDemoEventFlow &&
        ksys::evt::Manager::instance() && ksys::evt::Manager::instance()->getEventFlowMgr()) {
        ksys::evt::Manager::instance()->getEventFlowMgr()->unload(mDemoEventFlow);
        mDemoEventFlow = nullptr;
    }
}

// NON_MATCHING: codegen only. The early return is emitted before the body instead of after it
// and the field body group actor address is computed from the state base rather than from the
// critical section; register allocation also differs.
void DungeonMapState::addFieldBodyGroupActor(const ActorInfo& info) {
    const s32 group = info.mActor->getFieldBodyGroupId();
    if (group > 2u)
        return;

    mCriticalSection.lock();
    mFieldBodyGroupActors[group].assign(info);
    mCriticalSection.unlock();
}

DungeonMapState::FloorEntry* DungeonMapState::getFloorEntry(s32 floor, s32 entry) {
    floor = static_cast<u32>(floor) < 3 ? floor : 0;
    entry = static_cast<u32>(entry) < 10 ? entry : 0;
    return &mFloorEntries[floor].mEntries[entry];
}

// NON_MATCHING: codegen only. The compiler canonicalises the unsigned "selected floor < 2" test to
// a comparison against 1 and lays the early-return block out before the rest of the body, and it
// computes the actor-link index in 64 bits instead of 32. All calls and stored values match.
void DungeonMapState::handleRotationMsg(const RotationMsg& msg) {
    if (static_cast<u32>(mSelectedFloor) < 2u) {
        instance()->mFloorRotation = msg.mRotation;
    } else {
        if (mSelectedFloor != 3)
            return;

        const s32 index = msg.mType - 0x193;
        if (static_cast<u32>(index) > 2u)
            return;

        ActorLink& link = instance()->mActorLinks[msg.mType - 0x193];
        link.mRotation = msg.mRotation;
        link.mAngleX = msg.mAngleX;
        link.mAngleY = msg.mAngleY;
        link.mAngleZ = msg.mAngleZ;
        link.mIsActive = true;
    }
}

bool DungeonMapState::areFloorsReady() const {
    if (mFloorCount < 1)
        return true;

    for (s64 i = 0; i < mFloorCount; ++i) {
        const s64 index = static_cast<u64>(i) < 10 ? i : 0;
        const FloorEntry& entry = mFloorEntries[0].mEntries[index];
        if (entry.mType < 2 || entry.mType > 4)
            return false;
        if (entry.mAssignedType == -1)
            return false;
        if (!entry.mIsReady)
            return false;
    }

    return true;
}

// NON_MATCHING: codegen only. The compiler shares one "return true" block between the two
// short-circuited comparisons of case 3 in the original but emits a separate block for each
// here; the compared fields and the results are identical.
bool DungeonMapState::isSelectedFloorChanged() const {
    const s32* floor;
    switch (mSelectedFloor) {
    case 0:
        floor = &mFloorNumber0;
        break;
    case 1:
        floor = &mFloorNumber2;
        break;
    case 2:
        floor = &mFloorNumber4;
        break;
    case 3:
        return mSelectedFloorRotation[0] != mAngleValues1[0] ||
               mSelectedFloorRotation[1] != mAngleValues1[1] ||
               mSelectedFloorRotation[2] != mAngleValues1[2];
    case 4:
        floor = &mGearDirection;
        break;
    default:
        return false;
    }

    return mSelectedFloorRotation[0] != *floor;
}

bool DungeonMapState::isCameraMode0() const {
    return mCamera.mMode == 0;
}

bool DungeonMapState::isCameraMode1() const {
    return mCamera.mMode == 1;
}

void DungeonMapState::setCameraMode(s32 mode) {
    mCamera.mMode = mode;
}

f32 DungeonMapState::getFloorRotation(s32 index) const {
    return mCamera.mFloorRotations[static_cast<u32>(index) < 10 ? index : 0];
}

void DungeonMapState::resetFloorValues() {
    for (s32 i = 0; i < 10; ++i)
        mCamera.mFloorRotations[i] = 0.0f;
}

void DungeonMapState::setRotation(f32 rotation) {
    mCamera.mRotation = rotation;
}

f32 DungeonMapState::getRotation() const {
    return mCamera.mRotation;
}

s32 DungeonMapState::getCurrentFloorForStage() const {
    switch (Manager::instance()->mState) {
    case 0:
        return mFloorNumber0 + 1;
    case 1:
        return mFloorNumber2;
    case 2:
        return mFloorNumber4;
    case 4:
        return mGearDirection;
    default:
        return -1;
    }
}

bool DungeonMapState::isStickInputActive() const {
    return mCamera.mStickInputActive;
}

void DungeonMapState::setStickInputActive(bool active) {
    mCamera.mStickInputActive = active;
}

void DungeonMapState::FieldBodyGroupActor::assign(const ActorInfo& info) {
    mPos = info.mRot;
    mField2c = info.mField24;
    ksys::act::Actor* actor = info.mActor;
    if (actor) {
        if (mProcLink.hasProc())
            mProcLink.reset();
        mProcLink.acquire(actor, false);
    } else if (mProcLink.hasProc()) {
        mProcLink.reset();
    }
    mField08 = info.mPos;
    mField14 = info.mField18;
    mIsValid = true;
}

}  // namespace uking::ui
