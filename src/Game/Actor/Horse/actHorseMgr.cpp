#include "Game/Actor/Horse/actHorseMgr.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"

namespace uking::act {

SEAD_SINGLETON_DISPOSER_IMPL(HorseMgr)

// NON_MATCHING: the original value-initialises the registered-horse link array before constructing
// its elements, which makes it emit a zero-fill memset that clang omits because the constructors
// overwrite every byte afterwards. The member order and all initial values match.
HorseMgr::HorseMgr() : mReinitSlot(this, &HorseMgr::initHorseGameDataIters) {
    initHorseCallStateMaybe(reinterpret_cast<HorseCallState*>(mCallState));

    mHorsePosFlag = ksys::gdt::InvalidHandle;
    mHorseRotYFlag = ksys::gdt::InvalidHandle;
    mHorsePosForMapFlag = ksys::gdt::InvalidHandle;
    mLastRiddenHorsePosFlag = ksys::gdt::InvalidHandle;
    mLastRiddenHorseRotYFlag = ksys::gdt::InvalidHandle;
    mHorseExtraChargeNumFlag = ksys::gdt::InvalidHandle;
    mLastRiddenHorseExtraChargeNumFlag = ksys::gdt::InvalidHandle;
    mHorseFamiliarityFlag = ksys::gdt::InvalidHandle;
    mHorseActiveIndexFlag = ksys::gdt::InvalidHandle;
    mHorseActorNameFlag = ksys::gdt::InvalidHandle;
    mHorseIsLastRiddenOwnedFlag = ksys::gdt::InvalidHandle;
    mHorseLargeExistsFlag = ksys::gdt::InvalidHandle;
    mHorseZeldaExistsFlag = ksys::gdt::InvalidHandle;
}

HorseMgr::~HorseMgr() {
    mActiveHorseHandle.deleteProc();

    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->removeReinitCallback(mReinitSlot);

    destroyHorseCallStateMaybe(reinterpret_cast<HorseCallState*>(mCallState));
}

// NON_MATCHING: clang emits a normal call to addReinitCallback followed by a return instead of a
// tail call; the flag update itself matches.
void HorseMgr::init(sead::Heap* heap, bool flag) {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    mFlags.changeBit(bit, flag);
    initHorseGameDataIters(nullptr);
    ksys::gdt::Manager::instance()->addReinitCallback(mReinitSlot);
}

void HorseMgr::initHorseGameDataIters(ksys::gdt::Manager::ReinitEvent*) {
    mHorsePosFlag = ksys::gdt::Manager::instance()->getVec3fHandle("Horse_Pos");
    mHorseRotYFlag = ksys::gdt::Manager::instance()->getF32Handle("Horse_RotY");
    mHorsePosForMapFlag = ksys::gdt::Manager::instance()->getVec3fHandle("Horse_Pos_For_Map");
    mLastRiddenHorsePosFlag =
        ksys::gdt::Manager::instance()->getVec3fHandle("Last_Ridden_Horse_Pos");
    mLastRiddenHorseRotYFlag =
        ksys::gdt::Manager::instance()->getF32Handle("Last_Ridden_Horse_RotY");
    mHorseExtraChargeNumFlag =
        ksys::gdt::Manager::instance()->getS32Handle("Horse_Extra_Charge_Num");
    mLastRiddenHorseExtraChargeNumFlag =
        ksys::gdt::Manager::instance()->getS32Handle("Last_Ridden_Horse_Extra_Charge_Num");
    mHorseFamiliarityFlag = ksys::gdt::Manager::instance()->getF32ArrayHandle("Horse_Familiarity");
    mHorseActiveIndexFlag = ksys::gdt::Manager::instance()->getS32Handle("Horse_ActiveIndex");
    mHorseActorNameFlag = ksys::gdt::Manager::instance()->getStr64ArrayHandle("Horse_ActorName");
    mHorseIsLastRiddenOwnedFlag =
        ksys::gdt::Manager::instance()->getBoolHandle("Horse_Is_LastRidden_Owned");
    mHorseLargeExistsFlag = ksys::gdt::Manager::instance()->getBoolHandle("Horse_Large_Exists");
    mHorseZeldaExistsFlag = ksys::gdt::Manager::instance()->getBoolHandle("Horse_Zelda_Exists");
}

// NON_MATCHING: clang reuses the shared null string for the last two default HorseEntry strings and
// folds the empty-string checks to a zero test; the control flow and results match.
s32 HorseMgr::compactAndCountRegisteredHorses() {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit))
        return 5;

    const auto lock = sead::makeScopedLock(mCriticalSection);

    s32 num = 0;
    for (s32 i = 0; i != 5; ++i) {
        HorseEntry entry;
        const bool valid = readHorseEntry(&entry, i) && entry.actor_name[0] != '\0' &&
                           entry.user_name[0] != '\0' && entry.reins_name[0] != '\0' &&
                           entry.saddle_name[0] != '\0' && entry.mane_name[0] != '\0' &&
                           entry.familiarity <= 1.0f && entry.familiarity >= 0.0f &&
                           entry.collar_type >= 0 && entry.foot_type >= 0;

        if (valid) {
            if (i != num)
                writeHorseEntry(&entry, num);

            if (i == mOwnedHorseIndex) {
                mOwnedHorseIndex = num;
                ksys::gdt::Manager::instance()->setS32(num, mHorseActiveIndexFlag);
            }

            ++num;
        } else {
            if (i == mOwnedHorseIndex) {
                mOwnedHorseIndex = -1;
                ksys::gdt::Manager::instance()->setS32(-1, mHorseActiveIndexFlag);
            }
        }
    }

    return num;
}

// NON_MATCHING: clang schedules the two flag updates and their preceding comparisons slightly
// differently; the logic and results match.
void HorseMgr::initAndCreateHorseForStageGen(sead::Heap* heap, bool flag) {
    if (mOwnedHorseLink.hasProc())
        return;

    compactAndCountRegisteredHorses();

    bool has_large_horse = true;
    if (!hasRegisteredHorseOfRiddenAnimalType(6, false))
        has_large_horse = hasDeadHorseOfRiddenAnimalType(6, false);
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit_5 = 5;
    mFlags.changeBit(bit_5, has_large_horse);

    bool has_zelda_horse = true;
    if (!hasRegisteredHorseOfRiddenAnimalType(3, false))
        has_zelda_horse = hasDeadHorseOfRiddenAnimalType(3, false);
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit_6 = 6;
    mFlags.changeBit(bit_6, has_zelda_horse);

    createActiveHorseFromGameData(heap);

    bool value = false;
    ksys::gdt::Manager::instance()->getBool(mHorseIsLastRiddenOwnedFlag, &value);
    if (value)
        return;

    createHorse(heap, flag);
}

// NON_MATCHING: clang keeps the animal type in a register instead of reloading it from the stack,
// orders the familiarity bounds checks differently, and folds the empty-string checks to a zero
// test; the logic and results match.
bool HorseMgr::hasRegisteredHorseOfRiddenAnimalType(s32 animal_type, bool use_game_data) {
    for (s32 i = 0; i != 5; ++i) {
        HorseEntry entry;
        if (use_game_data ? readHorseEntry(&entry, i) : readHorseEntryFromParam(&entry, i)) {
            if (entry.actor_name[0] != '\0' && entry.user_name[0] != '\0' &&
                entry.reins_name[0] != '\0' && entry.saddle_name[0] != '\0' &&
                entry.mane_name[0] != '\0' && entry.familiarity <= 1.0f &&
                entry.familiarity >= 0.0f && entry.collar_type >= 0 && entry.foot_type >= 0) {
                if (ksys::act::getHorseUnitRiddenAnimalType(ksys::act::InfoData::instance(),
                                                            entry.actor_name) == animal_type)
                    return true;
            }
        }
    }

    return false;
}

// NON_MATCHING: same codegen differences as hasRegisteredHorseOfRiddenAnimalType.
bool HorseMgr::hasDeadHorseOfRiddenAnimalType(s32 animal_type, bool use_game_data) {
    for (s32 i = 0; i != 5; ++i) {
        HorseEntry entry;
        if (use_game_data ? readDeadHorseEntry(&entry, i) :
                            readDeadHorseEntryFromGameData(&entry, i)) {
            if (entry.actor_name[0] != '\0' && entry.user_name[0] != '\0' &&
                entry.reins_name[0] != '\0' && entry.saddle_name[0] != '\0' &&
                entry.mane_name[0] != '\0' && entry.familiarity <= 1.0f &&
                entry.familiarity >= 0.0f && entry.collar_type >= 0 && entry.foot_type >= 0) {
                if (ksys::act::getHorseUnitRiddenAnimalType(ksys::act::InfoData::instance(),
                                                            entry.actor_name) == animal_type)
                    return true;
            }
        }
    }

    return false;
}

}  // namespace uking::act
