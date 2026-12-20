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
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/Utils/Thread/Message.h"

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
// (it reuses an already computed empty-string pointer), checks the two familiarity bounds in the
// opposite order, and spills the callee-saved registers differently; every call and written value
// is identical.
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

// NON_MATCHING: the operands of the bit-setting OR are swapped (a commutative operation).
bool HorseMgr::setActiveHorseBeingCreated() {
    const bool in_use = mActiveHorseHandle.isAllocatedOrFailed();
    if (in_use) {
        // Kept volatile so the bit index stays on the stack, as in the original.
        volatile s32 bit = 8;
        mFlags.setBit(bit);
    }
    return in_use;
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
                proc->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            } else {
                mOwnedHorseLink.acquire(proc, false);
                applyHorseEntryToHorse(horse, horse->getRideable(), &entry, true);

                bool is_ride = false;
                ksys::gdt::Manager::instance()->getParam().get().getBool(&is_ride, "Horse_IsRide");
                bool last_ridden_owned = false;
                ksys::gdt::Manager::instance()->getBool(mHorseIsLastRiddenOwnedFlag,
                                                        &last_ridden_owned);
                if (!is_ride || !last_ridden_owned)
                    proc->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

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
                proc->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            } else {
                mRiddenHorseLink.acquire(proc, false);

                auto* horse = sead::DynamicCast<HorseBase>(proc);
                applyHorseEntryToHorse(horse, actor->getRideable(), &entry, false);

                bool is_ride = false;
                ksys::gdt::Manager::instance()->getParam().get().getBool(&is_ride, "Horse_IsRide");
                if (!is_ride)
                    proc->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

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

// NON_MATCHING: the bit-index spill slots and stack frame layout differ, and the flag update is
// duplicated into the two hasRegistered branches; every call, operand and result matches.
void HorseMgr::unregisterHorseSlot(s32 slot, bool flag, bool flag2, s32 value) {
    if (static_cast<u32>(slot) > 4)
        return;

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit))
        return;

    const auto lock = sead::makeScopedLock(mCriticalSection);

    bool dead_overflow = false;
    if (flag2) {
        s32 dead_index = compactAndCountDeadHorseEntries();
        if (dead_index >= 5) {
            removeDeadHorseEntry(0);
            dead_index = 4;
            dead_overflow = true;
        }

        HorseEntry entry;
        readHorseEntryFromParam(&entry, slot);
        entry.dead_cause = value;
        writeDeadHorseEntry(&entry, dead_index);
    }

    // Shift the remaining entries down to fill the freed slot.
    for (s32 i = slot; i < 5; ++i) {
        HorseEntry entry;
        if (i + 1 < 5)
            readHorseEntry(&entry, i + 1);
        writeHorseEntry(&entry, i);
    }

    if (mOwnedHorseIndex == slot) {
        mOwnedHorseIndex = -1;
        mActiveHorseHandle.deleteProc();

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
            if (flag2)
                mMesTransceiverId = *accessor.getMessageTransceiverId();
            else if (flag)
                accessor.deleteEx(ksys::act::BaseProc::DeleteReason::Normal);
        }
        mOwnedHorseLink.reset();
    } else if (mOwnedHorseIndex > slot) {
        --mOwnedHorseIndex;
    }

    ksys::gdt::Manager::instance()->setS32(mOwnedHorseIndex, mHorseActiveIndexFlag);

    bool has_large_horse = true;
    if (!hasRegisteredHorseOfRiddenAnimalType(6, true))
        has_large_horse = hasDeadHorseOfRiddenAnimalType(6, dead_overflow || flag2);
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit_5 = 5;
    mFlags.changeBit(bit_5, has_large_horse);

    bool has_zelda_horse = true;
    if (!hasRegisteredHorseOfRiddenAnimalType(3, true))
        has_zelda_horse = hasDeadHorseOfRiddenAnimalType(3, dead_overflow || flag2);
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit_6 = 6;
    mFlags.changeBit(bit_6, has_zelda_horse);
}

// NON_MATCHING: the operands of the final bit-test AND are swapped (a commutative operation).
void HorseMgr::deleteActiveHorse() {
    ksys::act::ActorLinkConstDataAccess accessor;
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mOwnedHorseLink.reset();
        mActiveHorseHandle.deleteProc();
    } else if (mActiveHorseHandle.isAllocatedOrFailed()) {
        mActiveHorseHandle.deleteProc();
    } else if (mOwnedHorseIndex == -1) {
        return;
    }

    mOwnedHorseIndex = -1;

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (mFlags.isOnBit(bit))
        ksys::gdt::Manager::instance()->setS32(-1, mHorseActiveIndexFlag);
}

// NON_MATCHING: the stack frame layout, instruction scheduling and the condition codes chosen for
// the familiarity bounds checks differ; every call, operand and result matches.
void HorseMgr::spawnRegisteredHorse(sead::Heap* heap, s32 index, const sead::Vector3f& pos,
                                    ksys::act::BaseProc* actor, bool flag) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mOwnedHorseLink.reset();
    }

    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, index))
        return;

    if (entry.actor_name[0] == sead::SafeString::cNullChar ||
        entry.user_name[0] == sead::SafeString::cNullChar ||
        entry.reins_name[0] == sead::SafeString::cNullChar ||
        entry.saddle_name[0] == sead::SafeString::cNullChar ||
        entry.mane_name[0] == sead::SafeString::cNullChar)
        return;

    if (entry.familiarity > 1.0f || entry.familiarity < 0.0f || entry.collar_type < 0 ||
        entry.foot_type < 0)
        return;

    ksys::act::InstParamPack params;
    params->addPosition(pos);
    params->add(sead::SafeString(entry.mane_name), "HorseManeName");
    params->add(sead::SafeString(entry.reins_name), "HorseReinsName");
    params->add(sead::SafeString(entry.saddle_name), "HorseSaddleName");
    params->add(true, "IsIncreaseSkeletalSlotNumLimit");

    ksys::act::ActorCreator::instance()->requestCreateActor(
        entry.actor_name, heap, &mActiveHorseHandle, &params, nullptr, 1);

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 8;
    mFlags.changeBit(bit, flag);

    if (actor)
        mSpawnedHorseLink.acquire(actor, false);
    else
        mSpawnedHorseLink.reset();

    mOwnedHorseIndex = index;

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit_0 = 0;
    if (mFlags.isOnBit(bit_0))
        ksys::gdt::Manager::instance()->setS32(index, mHorseActiveIndexFlag);
}

// NON_MATCHING: the register and stack-slot allocation differ, the operands of two commutative
// bit-test instructions are swapped, and the animal-type store is scheduled differently; every
// call and result matches.
s32 HorseMgr::getOwnedHorseRiddenAnimalType(s32* animal_type) {
    mFlags.resetBit(9);
    mFlags.resetBit(10);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor) && mOwnedHorseIndex >= 0) {
        *animal_type = HorseBase::getRiddenAnimalType(accessor);
        return mOwnedHorseIndex;
    }

    sead::SafeArray<HorseEntry, 5> entries;
    s32 index;
    if (findBestRegisteredHorseIndex(entries, &index)) {
        mOwnedHorseIndex = index;

        // Kept volatile so the bit index stays on the stack, as in the original.
        volatile s32 bit = 0;
        if (mFlags.isOnBit(bit))
            ksys::gdt::Manager::instance()->setS32(index, mHorseActiveIndexFlag);

        volatile s32 bit_9 = 9;
        mFlags.setBit(bit_9);

        *animal_type = ksys::act::getHorseUnitRiddenAnimalType(ksys::act::InfoData::instance(),
                                                               entries[index].actor_name);
        return mOwnedHorseIndex;
    }

    if (mOwnedHorseIndex >= 0)
        mOwnedHorseIndex = -1;

    volatile s32 bit_10 = 10;
    mFlags.setBit(bit_10);
    *animal_type = 1;
    return -1;
}

// NON_MATCHING: the loop's register allocation and initialisation order differ, some float-compare
// condition codes are the ordered variant, and the two tie-break updates are emitted in the
// opposite order; every call, operand and result matches.
bool HorseMgr::findBestRegisteredHorseIndex(sead::SafeArray<HorseEntry, 5>& entries,
                                            s32* out_index) {
    s32 best_index = -1;
    s32 best_charge = -1;

    for (s32 i = 0; i < 5; ++i) {
        if (!readHorseEntryFromParam(&entries[i], i))
            continue;

        const HorseEntry& entry = entries[i];
        if (entry.actor_name[0] == sead::SafeString::cNullChar ||
            entry.user_name[0] == sead::SafeString::cNullChar ||
            entry.reins_name[0] == sead::SafeString::cNullChar ||
            entry.saddle_name[0] == sead::SafeString::cNullChar ||
            entry.mane_name[0] == sead::SafeString::cNullChar)
            continue;

        if (entry.familiarity < 0.0f || entry.familiarity > 1.0f || entry.collar_type < 0 ||
            entry.foot_type < 0)
            continue;

        if (best_index < 0) {
            best_index = i;
            continue;
        }

        if (entry.familiarity == entries[best_index].familiarity) {
            if (best_charge < 0)
                best_charge = ksys::act::getHorseGearTopChargeNum(ksys::act::InfoData::instance(),
                                                                  entries[best_index].actor_name);

            const s32 charge = ksys::act::getHorseGearTopChargeNum(ksys::act::InfoData::instance(),
                                                                   entries[best_index].actor_name);
            if (charge > best_charge) {
                best_index = i;
                best_charge = charge;
            }
        } else if (entry.familiarity > entries[best_index].familiarity) {
            best_index = i;
            best_charge = -1;
        }
    }

    if (best_index < 0)
        return false;

    *out_index = best_index;
    return true;
}

// NON_MATCHING: the bit-index spill slot, some float-compare condition codes and the scheduling of
// one string address computation differ; every call, operand and result matches.
const char* HorseMgr::getActiveHorseCreateParams(ksys::act::InstParamPack& params) {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 10;
    if (mFlags.isOnBit(bit))
        return nullptr;
    bit = 9;
    if (!mFlags.isOnBit(bit))
        return nullptr;

    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, mOwnedHorseIndex))
        return nullptr;

    if (entry.actor_name[0] == sead::SafeString::cNullChar ||
        entry.user_name[0] == sead::SafeString::cNullChar ||
        entry.reins_name[0] == sead::SafeString::cNullChar ||
        entry.saddle_name[0] == sead::SafeString::cNullChar ||
        entry.mane_name[0] == sead::SafeString::cNullChar)
        return nullptr;

    if (entry.familiarity > 1.0f || entry.familiarity < 0.0f || entry.collar_type < 0 ||
        entry.foot_type < 0)
        return nullptr;

    params->add(sead::SafeString(entry.mane_name), "HorseManeName");
    params->add(true, "IsIncreaseSkeletalSlotNumLimit");
    return entry.actor_name;
}

// NON_MATCHING: the collar/foot range check is emitted as a separate branch instead of being
// folded into the familiarity comparison chain, and the bit-index spill slot differs; the returned
// pointer and every call match.
const char* HorseMgr::getActiveHorseReinsName() {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 10;
    if (mFlags.isOnBit(bit))
        return nullptr;
    bit = 9;
    if (!mFlags.isOnBit(bit))
        return nullptr;

    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, mOwnedHorseIndex))
        return nullptr;

    if (entry.actor_name[0] == sead::SafeString::cNullChar ||
        entry.user_name[0] == sead::SafeString::cNullChar ||
        entry.reins_name[0] == sead::SafeString::cNullChar ||
        entry.saddle_name[0] == sead::SafeString::cNullChar ||
        entry.mane_name[0] == sead::SafeString::cNullChar)
        return nullptr;

    return (entry.collar_type >= 0 && entry.foot_type >= 0 && entry.familiarity >= 0.0f &&
            entry.familiarity <= 1.0f) ?
               entry.reins_name :
               nullptr;
}

// NON_MATCHING: the collar/foot range check is emitted as a separate branch instead of being
// folded into the familiarity comparison chain, and the bit-index spill slot differs; the returned
// pointer and every call match.
const char* HorseMgr::getActiveHorseSaddleName() {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 10;
    if (mFlags.isOnBit(bit))
        return nullptr;
    bit = 9;
    if (!mFlags.isOnBit(bit))
        return nullptr;

    HorseEntry entry;
    if (!readHorseEntryFromParam(&entry, mOwnedHorseIndex))
        return nullptr;

    if (entry.actor_name[0] == sead::SafeString::cNullChar ||
        entry.user_name[0] == sead::SafeString::cNullChar ||
        entry.reins_name[0] == sead::SafeString::cNullChar ||
        entry.saddle_name[0] == sead::SafeString::cNullChar ||
        entry.mane_name[0] == sead::SafeString::cNullChar)
        return nullptr;

    return (entry.collar_type >= 0 && entry.foot_type >= 0 && entry.familiarity >= 0.0f &&
            entry.familiarity <= 1.0f) ?
               entry.saddle_name :
               nullptr;
}

// NON_MATCHING: the stack frame layout differs, the empty-string comparisons are folded to zero
// tests, the familiarity bounds are checked in the opposite order and the amiibo copy reloads the
// null character; every call, written value and control flow matches.
void HorseMgr::onActiveHorseCreated(HorseBase* horse) {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 9;
    if (mFlags.isOnBit(bit)) {
        HorseEntry entry;
        if (readHorseEntryFromParam(&entry, mOwnedHorseIndex)) {
            const bool valid = entry.actor_name[0] != '\0' && entry.user_name[0] != '\0' &&
                               entry.reins_name[0] != '\0' && entry.saddle_name[0] != '\0' &&
                               entry.mane_name[0] != '\0' && entry.familiarity <= 1.0f &&
                               entry.familiarity >= 0.0f && entry.collar_type >= 0 &&
                               entry.foot_type >= 0;
            if (valid) {
                horse->mAmiiboUidHash.copy(sead::SafeString(entry.amiibo_uid_hash));
                horse->setFamiliarity(entry.familiarity);
                horse->mCollarType = entry.collar_type;
                horse->mFootType = entry.foot_type;
            }
        }

        if (auto* placement_mgr = ksys::map::PlacementMgr::instance();
            placement_mgr && placement_mgr->mPlacementActors) {
            const f32 dist = ksys::map::getActorTraverseDist(horse->getName(), 1.0f);
            mActiveHorseTraverseDistSq = dist * dist;
        }

        mOwnedHorseLink.acquire(horse, false);
    }

    mFlags.resetBit(9);
    mFlags.resetBit(10);
    mActiveHorseLink.acquire(horse, false);
}

// NON_MATCHING: clang materialises the boolean result of the short-circuit expression with an
// extra AND and lays the early return out on the other side of the branch; the calls and results
// match.
bool HorseMgr::isCreatingActiveHorse() {
    if (!mActiveHorseHandle.isAllocatedOrFailed())
        return false;
    return !mActiveHorseHandle.isProcReady() && !mActiveHorseHandle.hasProcCreationFailed();
}

// NON_MATCHING: the HorseEntry default construction is folded, the empty-string comparison is
// folded to a zero test, the familiarity bounds use signed condition codes and the separate
// return-(-1) blocks are merged; every call, operand and result matches.
s32 HorseMgr::resurrectHorse(s32 index) {
    HorseEntry entry;
    if (!readDeadHorseEntryFromGameData(&entry, index))
        return -1;

    if (entry.actor_name[0] == '\0' || entry.user_name[0] == '\0' || entry.reins_name[0] == '\0' ||
        entry.saddle_name[0] == '\0' || entry.mane_name[0] == '\0')
        return -1;

    if (entry.familiarity > 1.0f || entry.familiarity < 0.0f || entry.collar_type < 0 ||
        entry.foot_type < 0)
        return -1;

    const s32 new_index = compactAndCountRegisteredHorses();
    if (static_cast<u32>(new_index) > 4)
        return -1;

    writeHorseEntry(&entry, new_index);
    removeDeadHorseEntry(index);

    ksys::PlayReportMgr::instance()->reportDebug("HorseResurrected",
                                                 sead::SafeString(entry.actor_name));
    return new_index;
}

// NON_MATCHING: the entry and bit-index stack slots are allocated differently and two commutative
// bit-test operands are swapped; the loop, every call and every written value matches.
void HorseMgr::removeDeadHorseEntry(s32 index) {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit) || static_cast<u32>(index) > 4)
        return;

    // Shift the remaining entries down to fill the freed slot.
    for (s32 i = index; i < 5; ++i) {
        HorseEntry entry;
        if (i + 1 < 5)
            readDeadHorseEntry(&entry, i + 1);
        writeDeadHorseEntry(&entry, i);
    }
}

bool HorseMgr::setOwnedHorseMane(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        return false;

    setHorseEquipmentChangedFlag(accessor, true);
    setHorseMane(accessor, name, heap);
    return true;
}

void HorseMgr::buyOwnedHorseMane(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
        setHorseEquipmentChangedFlag(accessor, false);
        setHorseMane(accessor, name, heap);
    }
}

bool HorseMgr::setOwnedHorseReins(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        return false;

    setHorseEquipmentChangedFlag(accessor, true);
    setHorseReins(accessor, name, heap);
    return true;
}

void HorseMgr::buyOwnedHorseReins(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
        setHorseEquipmentChangedFlag(accessor, false);
        setHorseReins(accessor, name, heap);
    }
}

bool HorseMgr::setOwnedHorseSaddle(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        return false;

    setHorseEquipmentChangedFlag(accessor, true);
    setHorseSaddle(accessor, name, heap);
    return true;
}

void HorseMgr::buyOwnedHorseSaddle(const sead::SafeString& name, sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor)) {
        setHorseEquipmentChangedFlag(accessor, false);
        setHorseSaddle(accessor, name, heap);
    }
}

// NON_MATCHING: the accessor and bit-index stack slots are allocated differently and the
// bit-setting OR operands are swapped (a commutative operation); the calls, operands and results
// match.
bool HorseMgr::markOwnedHorseEquipmentChanged() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        return false;

    setHorseEquipmentChangedFlag(accessor, false);

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 2;
    mFlags.setBit(bit);
    return true;
}

// NON_MATCHING: the branch is laid out with the opposite polarity, the boolean is materialised
// differently and the bit-test AND operands are swapped; the lock, calls and results match.
bool HorseMgr::isFamiliarityChecked() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (static_cast<u32>(mOwnedHorseIndex) > 4)
        return false;

    bool value = false;
    return ksys::gdt::Manager::instance()->getParam().get().getBool(
               &value, "Horse_IsFamiliarityChecked", mOwnedHorseIndex) &&
           value;
}

// NON_MATCHING: the operands of the bit-setting OR are swapped (a commutative operation); every
// instruction and the results otherwise match.
bool HorseMgr::setFamiliarityChecked() {
    if (!mOwnedHorseLink.hasProc())
        return false;

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 3;
    mFlags.setBit(bit);
    return true;
}

// NON_MATCHING: the actor position is loaded later and the radius product is scheduled
// differently; every call, operand and result matches.
bool HorseMgr::tryCallHorse(ksys::act::Actor* actor, f32 radius) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        return false;

    if (tryStartHorseCall(reinterpret_cast<HorseCallState*>(mCallState), this, actor))
        return true;

    if (accessor.isStateCalc()) {
        const sead::Matrix34f& horse_mtx = accessor.getActorMtx();
        const sead::Matrix34f& actor_mtx = actor->getMtx();
        const f32 dx = actor_mtx(0, 3) - horse_mtx(0, 3);
        const f32 dz = actor_mtx(2, 3) - horse_mtx(2, 3);
        if (dx * dx + dz * dz <= radius * radius) {
            actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                    ksys::MessageType(0x13800000), actor, true);
            return true;
        }
    }

    ksys::gdt::Manager::instance()->setS32(1, "Horse_UnreachableCause");
    return false;
}

HorseBase* HorseMgr::getActiveHorse() {
    auto* proc = mOwnedHorseLink.getProc(nullptr);
    return sead::DynamicCast<HorseBase>(proc);
}

void HorseMgr::unregisterActiveHorseByActor(ksys::act::BaseProc* proc, bool flag, bool flag2,
                                            s32 value) {
    if (!proc)
        return;
    if (!mOwnedHorseLink.hasProcById(proc))
        return;

    const auto lock = sead::makeScopedLock(mCriticalSection);
    unregisterHorseSlot(mOwnedHorseIndex, flag, flag2, value);
}

// NON_MATCHING: the entry and bit-index stack slots are allocated differently, the empty-string
// checks are folded to zero tests and the familiarity bounds are checked in the opposite order;
// every call, operand and result matches.
s32 HorseMgr::compactAndCountDeadHorseEntries() {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit))
        return 5;

    s32 num = 0;
    for (s32 i = 0; i != 5; ++i) {
        HorseEntry entry;
        if (!readDeadHorseEntry(&entry, i))
            continue;

        const bool valid = entry.actor_name[0] != '\0' && entry.user_name[0] != '\0' &&
                           entry.reins_name[0] != '\0' && entry.saddle_name[0] != '\0' &&
                           entry.mane_name[0] != '\0' && entry.familiarity <= 1.0f &&
                           entry.familiarity >= 0.0f && entry.collar_type >= 0 &&
                           entry.foot_type >= 0;
        if (!valid)
            continue;

        if (i != num)
            writeDeadHorseEntry(&entry, num);
        ++num;
    }

    return num;
}

// NON_MATCHING: the string literals are materialised slightly differently, the stack frame layout
// differs and the bit-test AND operands are swapped (a commutative operation); every call,
// operand and written value matches.
void HorseMgr::writeDeadHorseEntry(const HorseEntry* entry, s32 index) const {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit))
        return;

    ksys::gdt::Manager::instance()->setStr64(entry->actor_name, "DeadHorse_ActorName", index);
    ksys::gdt::Manager::instance()->setF32(entry->familiarity, "DeadHorse_Familiarity", index);
    ksys::gdt::Manager::instance()->setS32(entry->collar_type, "DeadHorse_CollarType", index);
    ksys::gdt::Manager::instance()->setS32(entry->foot_type, "DeadHorse_FootType", index);
    ksys::gdt::Manager::instance()->setStr64(entry->user_name, "DeadHorse_UserName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->reins_name, "DeadHorse_ReinsName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->saddle_name, "DeadHorse_SaddleName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->mane_name, "DeadHorse_ManeName", index);
    ksys::gdt::Manager::instance()->setStr64(entry->amiibo_uid_hash, "DeadHorse_AmiiboUidHash",
                                             index);
    ksys::gdt::Manager::instance()->setS32(entry->ride_time_sec, "DeadHorse_RideTimeSec", index);
    ksys::gdt::Manager::instance()->setS32(entry->dead_cause, "DeadHorse_DeadCause", index);
}

// NON_MATCHING: the HorseEntry default string construction is folded and the register and slot
// allocation of the traverse-distance check differs; every call, operand and written value
// matches.
void HorseMgr::setRiddenHorseMaybe(ksys::act::Actor* actor) {
    if (!actor) {
        mRiddenHorseLink.reset();
        return;
    }

    if (!actor->getRideable())
        return;

    if (mRiddenHorseLink.hasProcById(actor))
        return;

    mRiddenHorseLink.acquire(actor, false);

    HorseEntry entry;
    entry.actor_name = actor->getName().cstr();

    if (auto* horse = sead::DynamicCast<HorseBase>(actor)) {
        entry.mane_name = horse->getManeName().cstr();
        entry.amiibo_uid_hash = horse->mAmiiboUidHash.cstr();
        entry.familiarity = horse->getFamiliarity();
        entry.collar_type = horse->mCollarType;
        entry.foot_type = horse->mFootType;
    }

    writeHorseEntry(&entry, 5);

    if (auto* placement_mgr = ksys::map::PlacementMgr::instance();
        placement_mgr && placement_mgr->mPlacementActors) {
        const f32 dist = ksys::map::getActorTraverseDist(sead::SafeString(entry.actor_name), 1.0f);
        mCreateHorseTraverseDistSq = dist * dist;
    }
}

bool HorseMgr::isLinkedToActor(ksys::act::BaseProc* proc) const {
    if (proc && mRiddenHorseLink.hasProcById(proc))
        return true;
    return false;
}

ksys::act::Actor* HorseMgr::getRiddenHorseActor() {
    auto* proc = mRiddenHorseLink.getProc(nullptr);
    return sead::DynamicCast<ksys::act::Actor>(proc);
}

bool HorseMgr::isAmiiboUsed(const sead::SafeString& name) const {
    for (s32 i = 0; i < 10; ++i) {
        const char* uid_hash = nullptr;
        if (ksys::gdt::Manager::instance()->getParam().get().getStr64(
                &uid_hash, "Horse_UsedAmiiboUidHash", i)) {
            if (name == sead::SafeString(uid_hash))
                return true;
        }
    }

    return false;
}

// NON_MATCHING: the horse-link index is computed from a sign-extended 32-bit counter instead of a
// direct shift, and the register allocation of the amiibo comparison differs; every call and
// result matches.
bool HorseMgr::isUnregisteredHorseAmiibo(const sead::SafeString& name) {
    if (name.isEmpty())
        return false;

    for (s32 i = 0; i < 5; ++i) {
        const char* uid_hash = nullptr;
        if (ksys::gdt::Manager::instance()->getParam().get().getStr64(&uid_hash,
                                                                      "Horse_AmiiboUidHash", i)) {
            if (name == sead::SafeString(uid_hash))
                return false;
        }
    }

    for (s32 i = 0; i != 10; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mHorseLinks[i], &accessor) &&
            HorseBase::getAmiiboUidHash(accessor) == name && !accessor.isStateSleep())
            return false;
    }

    return true;
}

// NON_MATCHING: clang lowers the three loops differently (the exits are merged through a shared
// result value and the horse-link counter is kept as a sign-extended value) and allocates the
// stack slots at different offsets; every call, condition and written value matches.
void HorseMgr::registerAmiiboMaybe(HorseBase* horse, const sead::SafeString& name) {
    if (!horse || name.isEmpty())
        return;

    horse->mAmiiboUidHash.copy(name);

    // Find a free slot for the new horse, replacing any entry that still refers to the same
    // amiibo.
    bool found = false;
    for (s32 i = 0; i != 10; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mHorseLinks[i], &accessor)) {
            if (HorseBase::getAmiiboUidHash(accessor) == name) {
                // Make sure the horse is awake before it is deleted.
                accessor.isStateSleep();
                accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
                mHorseLinks[i].reset();
            }
        }

        if (!found && !mHorseLinks[i].hasProc()) {
            mHorseLinks[i].acquire(horse, false);
            found = true;
        }
    }

    if (!found)
        mHorseLinks[0].acquire(horse, false);

    // Remove the amiibo from the dead horse records; the record is freed as soon as it is
    // removed, so the same index is re-checked after a removal.
    for (s32 i = 0; i < 5;) {
        const char* uid_hash = nullptr;
        if (ksys::gdt::Manager::instance()->getParam().get1().getStr64(
                &uid_hash, "DeadHorse_AmiiboUidHash", i) &&
            name == sead::SafeString(uid_hash)) {
            removeDeadHorseEntry(i);
        } else {
            ++i;
        }
    }

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 0;
    if (!mFlags.isOnBit(bit))
        return;

    // Store the amiibo uid hash in the first unused game data slot.
    for (s32 i = 0; i != 10; ++i) {
        const char* uid_hash = nullptr;
        if (ksys::gdt::Manager::instance()->getParam().get().getStr64(
                &uid_hash, "Horse_UsedAmiiboUidHash", i) &&
            uid_hash[0] != sead::SafeString::cNullChar) {
            if (name == sead::SafeString(uid_hash))
                return;
            continue;
        }

        if (ksys::gdt::Manager::instance()->setStr64(name.cstr(), "Horse_UsedAmiiboUidHash", i))
            return;
    }

    // No slot was free; shift the entries down and put this amiibo in the last slot.
    for (s32 i = 1; i < 10; ++i) {
        const char* uid_hash = nullptr;
        if (ksys::gdt::Manager::instance()->getParam().get().getStr64(&uid_hash,
                                                                      "Horse_UsedAmiiboUidHash", i))
            ksys::gdt::Manager::instance()->setStr64(uid_hash, "Horse_UsedAmiiboUidHash", i - 1);
    }

    ksys::gdt::Manager::instance()->setStr64(name.cstr(), "Horse_UsedAmiiboUidHash", 9);
}

// NON_MATCHING: clang folds away the two locals that only feed the assertion (the expected and the
// horse's actual animal type) instead of materialising them on the stack; every call and accessor
// operation matches.
void HorseMgr::registerLargeHorse(HorseBase* horse) {
    // Large horses are ridden animal type 6.
    const s32 animal_type = 6;
    const s32 ridden_animal_type = horse->getRiddenAnimalType();
    SEAD_ASSERT(animal_type == ridden_animal_type);

    if (mLargeHorseLink.hasProcById(horse))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLargeHorseLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

    mLargeHorseLink.acquire(horse, false);
}

// NON_MATCHING: same folded assertion locals as registerLargeHorse.
void HorseMgr::registerZeldaHorse(HorseBase* horse) {
    // Zelda's white horse is ridden animal type 3.
    const s32 animal_type = 3;
    const s32 ridden_animal_type = horse->getRiddenAnimalType();
    SEAD_ASSERT(animal_type == ridden_animal_type);

    if (mZeldaHorseLink.hasProcById(horse))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mZeldaHorseLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

    mZeldaHorseLink.acquire(horse, false);
}

// NON_MATCHING: the operands of the flag-setting OR are swapped (a commutative operation).
void HorseMgr::sleepHorsesForDeleteAllActors(s32 reset_type) {
    if (reset_type != 2)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mOwnedHorseLink, &accessor))
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

    if (mRiddenHorseLink != mOwnedHorseLink &&
        ksys::act::acquireActor(&mRiddenHorseLink, &accessor))
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 4;
    mFlags.setBit(bit);
}

void HorseMgr::clearHorsesSleptFlag() {
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 4;
    mFlags.resetBit(bit);
}

void HorseMgr::addHorseRideTimeSec(s32 add_sec, bool use_active_horse) {
    s32 index;
    if (use_active_horse) {
        index = mOwnedHorseIndex;
        if (index < 0)
            return;
    } else {
        // The last ridden horse is stored in the sixth horse record.
        index = 5;
    }

    s32 ride_time = 0;
    if (!ksys::gdt::Manager::instance()->getParam().get().getS32(&ride_time, "Horse_RideTimeSec",
                                                                 index))
        return;

    ksys::gdt::Manager::instance()->setS32(ride_time + add_sec, "Horse_RideTimeSec", index);
}

}  // namespace uking::act
