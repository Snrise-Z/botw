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
    mField18 = info.mField1c;
    mField1c = info.mField20;
    mIsValid = true;
}

}  // namespace uking::ui
