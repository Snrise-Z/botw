#include "Game/Actor/Horse/actHorseMgr.h"

#include <math/seadVector.h>
#include <prim/seadScopedLock.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::act {

SEAD_SINGLETON_DISPOSER_IMPL(HorseMgr)

const sead::SafeString HorseMgr::sHorseManeLinkNames[2][2] = {
    {"Horse_Link_Mane", "Horse_Link_Mane_Reduction"},
    {"Horse_Link_Mane_01", "Horse_Link_Mane_01_Reduction"},
};
const sead::SafeString HorseMgr::sHorseManeLinkNamesLarge[1][2] = {
    {"Horse_Link_Mane_00L", "Horse_Link_Mane_00L_Reduction"},
};

const sead::SafeString HorseMgr::sHorseReinsName("GameRomHorseReins_00");
const sead::SafeString HorseMgr::sHorseReinsName00L("GameRomHorseReins_00L");
const sead::SafeString HorseMgr::sHorseReinsName06("GameRomHorseReins_06");
const sead::SafeString HorseMgr::sHorseSaddleName("GameRomHorseSaddle_00");
const sead::SafeString HorseMgr::sHorseSaddleName00L("GameRomHorseSaddle_00L");
const sead::SafeString HorseMgr::sHorseSaddleName00S("GameRomHorseSaddle_00S");
const sead::SafeString HorseMgr::sHorseSaddleName06("GameRomHorseSaddle_06");

const sead::SafeString* const HorseMgr::sHorseReinsNames[10] = {
    &sHorseReinsName,
    &sHorseReinsName,
    &sHorseReinsName,
    &sHorseReinsName06,
    &sead::SafeString::cEmptyString,
    &sHorseReinsName00L,
    &sead::SafeString::cEmptyString,
    &sead::SafeString::cEmptyString,
    &sead::SafeString::cEmptyString,
    &sead::SafeString::cEmptyString,
};
const sead::SafeString* const HorseMgr::sHorseSaddleNames[10] = {
    &sHorseSaddleName,
    &sHorseSaddleName,
    &sHorseSaddleName,
    &sHorseSaddleName06,
    &sead::SafeString::cEmptyString,
    &sHorseSaddleName00L,
    &sHorseSaddleName00S,
    &sead::SafeString::cEmptyString,
    &sead::SafeString::cEmptyString,
    &sead::SafeString::cEmptyString,
};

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

// NON_MATCHING: register allocation only; the object pointer and the accumulated result use the
// opposite registers, and the last AND is sunk past the branch. Calls, operands and results match.
bool HorseMgr::readHorseEntryFromParam(HorseEntry* entry, s32 index) const {
    bool ok =
        ksys::gdt::Manager::instance()->getStr64(mHorseActorNameFlag, &entry->actor_name, index);
    ok &= ksys::gdt::Manager::instance()->getF32(mHorseFamiliarityFlag, &entry->familiarity, index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getStr64(&entry->user_name,
                                                                    "Horse_UserName", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getStr64(&entry->reins_name,
                                                                    "Horse_ReinsName", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getStr64(&entry->saddle_name,
                                                                    "Horse_SaddleName", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getStr64(&entry->mane_name,
                                                                    "Horse_ManeName", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getStr64(&entry->amiibo_uid_hash,
                                                                    "Horse_AmiiboUidHash", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getS32(&entry->collar_type,
                                                                  "Horse_CollarType", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getS32(&entry->foot_type,
                                                                  "Horse_FootType", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getS32(&entry->ride_time_sec,
                                                                  "Horse_RideTimeSec", index);
    ok &= ksys::gdt::Manager::instance()->getParam().get().getBool(
        &entry->is_familiarity_checked, "Horse_IsFamiliarityChecked", index);
    return ok;
}

// NON_MATCHING: clang emits one fewer virtual cstr() call when default-constructing HorseEntry
// (it reuses the empty-string getStringTop() value for mane_name), checks the two familiarity
// bounds in the opposite order, and spills the callee-saved registers differently; every call and
// written value is identical.
void HorseMgr::createActiveHorseFromGameData(sead::Heap* heap) {
    s32 active_index;
    if (!ksys::gdt::Manager::instance()->getS32(mHorseActiveIndexFlag, &active_index) ||
        static_cast<u32>(active_index) > 4)
        return;

    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, active_index))
        return;

    const bool valid = entry.actor_name[0] != sead::SafeString::cNullChar &&
                       entry.user_name[0] != sead::SafeString::cNullChar &&
                       entry.reins_name[0] != sead::SafeString::cNullChar &&
                       entry.saddle_name[0] != sead::SafeString::cNullChar &&
                       entry.mane_name[0] != sead::SafeString::cNullChar &&
                       entry.familiarity <= 1.0f && entry.familiarity >= 0.0f &&
                       entry.collar_type >= 0 && entry.foot_type >= 0;
    if (!valid)
        return;

    sead::Vector3f pos;
    if (!ksys::gdt::Manager::instance()->getVec3f(mHorsePosFlag, &pos))
        return;

    f32 rot_y;
    if (!ksys::gdt::Manager::instance()->getF32(mHorseRotYFlag, &rot_y))
        rot_y = 0.0f;

    ksys::aoc::Manager::instance()->getSomePos(&pos, nullptr, nullptr);

    ksys::act::InstParamPack params;
    params->addPosition(pos);
    params->addRotation(sead::Vector3f(0.0f, -rot_y, 0.0f));
    params->add(sead::SafeString(entry.mane_name), "HorseManeName");
    params->add(sead::SafeString(entry.reins_name), "HorseReinsName");
    params->add(sead::SafeString(entry.saddle_name), "HorseSaddleName");
    params->add(true, "IsIncreaseSkeletalSlotNumLimit");

    if (ksys::act::ActorCreator::instance()->requestCreateActor(
            entry.actor_name, heap, &mActiveHorseHandle, &params, nullptr, 1)) {
        const auto lock = sead::makeScopedLock(mCriticalSection);
        mOwnedHorseIndex = active_index;
    }
}

// NON_MATCHING: the HorseEntry default string initialisation emits a different number of virtual
// cstr() calls and the callee-saved registers and temporary strings are allocated differently;
// logic and results match.
void HorseMgr::createHorse(sead::Heap* heap, bool flag) {
    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, 5) || entry.actor_name[0] == sead::SafeString::cNullChar)
        return;

    if (!flag && ksys::act::getHorseUnitRiddenAnimalType(ksys::act::InfoData::instance(),
                                                         entry.actor_name) == 9) {
        ksys::gdt::Manager::instance()->setStr64("", mHorseActorNameFlag, 5);
        return;
    }

    sead::Vector3f pos;
    if (!ksys::gdt::Manager::instance()->getVec3f(mLastRiddenHorsePosFlag, &pos))
        return;

    f32 rot_y;
    if (!ksys::gdt::Manager::instance()->getF32(mLastRiddenHorseRotYFlag, &rot_y))
        rot_y = 0.0f;

    bool is_played_demo146;
    if (!ksys::gdt::Manager::instance()->getParam().get().getBool(&is_played_demo146,
                                                                  "IsPlayed_Demo146_0"))
        is_played_demo146 = false;

    ksys::aoc::Manager::instance()->getSomePos(&pos, nullptr, nullptr);

    ksys::act::InstParamPack params;
    params->addPosition(pos);
    params->addRotation(sead::Vector3f(0.0f, -rot_y, 0.0f));
    if (is_played_demo146) {
        params->add(sHorseReinsName, "HorseReinsName");
        params->add(sHorseSaddleName, "HorseSaddleName");
    }

    ksys::act::ActorCreator::instance()->requestCreateActor(
        entry.actor_name, heap, &mCreateHorseHandle, &params, nullptr, 1);
}

// NON_MATCHING: same HorseEntry cstr() folding and familiarity-check ordering as
// createActiveHorseFromGameData, plus register and stack-slot allocation differences; the control
// flow, calls and written values match.
bool HorseMgr::isGenerating() {
    if (mActiveHorseHandle.isAllocatedOrFailed() && !mActiveHorseHandle.hasProcCreationFailed()) {
        if (!mActiveHorseHandle.isProcReady())
            return true;

        HorseEntry entry;
        const bool valid = readHorseEntryFromParam(&entry, mOwnedHorseIndex) &&
                           entry.actor_name[0] != sead::SafeString::cNullChar &&
                           entry.user_name[0] != sead::SafeString::cNullChar &&
                           entry.reins_name[0] != sead::SafeString::cNullChar &&
                           entry.saddle_name[0] != sead::SafeString::cNullChar &&
                           entry.mane_name[0] != sead::SafeString::cNullChar &&
                           entry.familiarity <= 1.0f && entry.familiarity >= 0.0f &&
                           entry.collar_type >= 0 && entry.foot_type >= 0;
        if (!valid) {
            const auto lock = sead::makeScopedLock(mCriticalSection);
            mOwnedHorseIndex = -1;
            mActiveHorseHandle.deleteProc();
        } else {
            auto* proc = mActiveHorseHandle.releaseAndWakeProc();
            auto* horse = sead::DynamicCast<HorseBase>(proc);
            if (!horse) {
                const auto lock = sead::makeScopedLock(mCriticalSection);
                mOwnedHorseIndex = -1;
                proc->deleteLater(ksys::act::BaseProc::DeleteReason::_0);
            } else {
                mOwnedHorseLink.acquire(proc, false);
                applyHorseEntryToHorse(horse, horse->getRideable(), &entry, true);

                bool is_ride = false;
                ksys::gdt::Manager::instance()->getParam().get().getBool(&is_ride, "Horse_IsRide");
                bool last_ridden_owned = false;
                ksys::gdt::Manager::instance()->getBool(mHorseIsLastRiddenOwnedFlag,
                                                        &last_ridden_owned);
                if (!is_ride || !last_ridden_owned)
                    proc->sleep(ksys::act::BaseProc::SleepWakeReason::_0);

                if (auto* placement_mgr = ksys::map::PlacementMgr::instance();
                    placement_mgr && placement_mgr->mPlacementActors) {
                    const f32 dist =
                        ksys::map::getActorTraverseDist(sead::SafeString(entry.actor_name), 1.0f);
                    mActiveHorseTraverseDistSq = dist * dist;
                }

                if (last_ridden_owned)
                    mRiddenHorseLink.acquire(proc, false);
            }
        }
    }

    if (mCreateHorseHandle.isAllocatedOrFailed() && !mCreateHorseHandle.hasProcCreationFailed()) {
        if (!mCreateHorseHandle.isProcReady())
            return true;

        HorseEntry entry;
        if (!readHorseEntryFromParam(&entry, 5) ||
            entry.actor_name[0] == sead::SafeString::cNullChar) {
            mCreateHorseHandle.deleteProc();
        } else {
            auto* proc = mCreateHorseHandle.releaseAndWakeProc();
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            if (!actor) {
                proc->deleteLater(ksys::act::BaseProc::DeleteReason::_0);
            } else {
                mRiddenHorseLink.acquire(proc, false);

                auto* horse = sead::DynamicCast<HorseBase>(proc);
                applyHorseEntryToHorse(horse, actor->getRideable(), &entry, false);

                bool is_ride = false;
                ksys::gdt::Manager::instance()->getParam().get().getBool(&is_ride, "Horse_IsRide");
                if (!is_ride)
                    proc->sleep(ksys::act::BaseProc::SleepWakeReason::_0);

                if (auto* placement_mgr = ksys::map::PlacementMgr::instance();
                    placement_mgr && placement_mgr->mPlacementActors) {
                    const f32 dist =
                        ksys::map::getActorTraverseDist(sead::SafeString(entry.actor_name), 1.0f);
                    mCreateHorseTraverseDistSq = dist * dist;
                }
            }
        }
    }

    return false;
}

// NON_MATCHING: the operands of the final bit-test AND are swapped (a commutative operation);
// every instruction, its order and the results otherwise match.
void HorseMgr::writeHorseEntry(const HorseEntry* entry, s32 index) const {
    // Kept volatile so the bit index stays on the stack, as in the original.
    {
        volatile s32 bit = 0;
        if (!mFlags.isOnBit(bit))
            return;
    }

    ksys::gdt::Manager::instance()->setStr64(entry->actor_name, mHorseActorNameFlag, index);
    ksys::gdt::Manager::instance()->setF32(entry->familiarity, mHorseFamiliarityFlag, index);
    ksys::gdt::Manager::instance()->setStr64(entry->user_name, "Horse_UserName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->reins_name, "Horse_ReinsName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->saddle_name, "Horse_SaddleName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->mane_name, "Horse_ManeName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->amiibo_uid_hash, "Horse_AmiiboUidHash", index);
    ksys::gdt::Manager::instance()->setS32(entry->collar_type, "Horse_CollarType", index);
    ksys::gdt::Manager::instance()->setS32(entry->foot_type, "Horse_FootType", index);
    ksys::gdt::Manager::instance()->setS32(entry->ride_time_sec, "Horse_RideTimeSec", index);
    ksys::gdt::Manager::instance()->setBool(entry->is_familiarity_checked,
                                            "Horse_IsFamiliarityChecked", index);
}

// NON_MATCHING: the zero-initialisation of the accessor's last byte is scheduled before the
// acquire call instead of after it; every instruction and the results otherwise match.
bool HorseMgr::registerAndActivateHorse(HorseBase* horse, const sead::SafeString& user_name,
                                        bool flag) {
    if (!horse)
        return false;

    if (mOwnedHorseLink.hasProcById(horse))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    accessor.acquire(horse);
    if (!registerHorse(accessor, user_name, flag))
        return false;

    finishHorseRegistration(horse);
    mRegistrationSlot = -1;
    return true;
}

bool HorseMgr::registerNpcHorse(ksys::act::BaseProcLink* link, const sead::SafeString& user_name,
                                bool flag) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return false;

    if (!HorseBase::isHorse(accessor))
        return false;

    if (mOwnedHorseLink == *link)
        return true;

    if (!registerHorse(accessor, user_name, flag))
        return false;

    mNpcHorseLink = *link;
    return true;
}

bool HorseMgr::isActiveHorse(ksys::act::BaseProc* proc) const {
    if (proc && mOwnedHorseLink.hasProcById(proc))
        return true;
    return false;
}

bool HorseMgr::isActiveHorseLink(const ksys::act::BaseProcLink& link) const {
    return mOwnedHorseLink == link;
}

}  // namespace uking::act
