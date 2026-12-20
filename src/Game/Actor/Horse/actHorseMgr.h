#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/Horse/actHorseCallState.h"
#include "Game/Actor/Horse/actHorseEntry.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class InfoData;
class InstParamPack;
}  // namespace ksys::act

namespace uking::act {

class HorseBase;
class Rideable;

/// Manages the horses that the player has registered.
class HorseMgr {
    HorseMgr();
    ~HorseMgr();
    SEAD_SINGLETON_DISPOSER(HorseMgr)

public:
    void init(sead::Heap* heap, bool flag);

    /// Creates (and possibly spawns) a horse for the current stage generation, unless the player
    /// already owns an active horse.
    void initAndCreateHorseForStageGen(sead::Heap* heap, bool flag);

    /// Reads the game data flags used to store the player's horses.
    void initHorseGameDataIters(ksys::gdt::Manager::ReinitEvent* event);

    /// Removes invalid entries and returns the number of registered horses that remain.
    s32 compactAndCountRegisteredHorses();
    /// Removes dead horse entries and returns the number of dead horses that remain.
    s32 compactAndCountDeadHorseEntries();

    /// Moves the dead horse with the given index back into the registered horse records and
    /// returns its new index, or -1 if it could not be resurrected.
    s32 resurrectHorse(s32 index);

    /// Returns whether the horse familiarity game data flag has already been set.
    bool isFamiliarityChecked();

    /// Sets the horse familiarity game data flag if a horse is registered.
    bool setFamiliarityChecked();

    /// Returns whether the given link refers to the currently owned horse.
    bool isActiveHorseLink(const ksys::act::BaseProcLink& link) const;

    /// Writes the ridden animal type of the currently owned horse to @a animal_type and returns
    /// the index of that horse, or -1 if there is no owned horse.
    s32 getOwnedHorseRiddenAnimalType(s32* animal_type);

    /// Deletes the horse the player currently owns, if any.
    void deleteActiveHorse();

    /// Spawns the registered horse with the given index at @a pos and makes it the active horse.
    void spawnRegisteredHorse(sead::Heap* heap, s32 index, const sead::Vector3f& pos,
                              ksys::act::BaseProc* actor, bool flag);

    /// Fills @a params with the creation parameters of the currently owned horse and returns its
    /// actor name, or nullptr if there is no valid owned horse.
    const char* getActiveHorseCreateParams(ksys::act::InstParamPack& params);

    /// Returns the player's currently owned horse actor, or nullptr if it has not been created.
    HorseBase* getActiveHorse();
    /// Returns the actor the player is currently riding, or nullptr if there is none.
    ksys::act::Actor* getRiddenHorseActor();
    /// Returns whether @a proc is the actor the player is currently riding.
    bool isLinkedToActor(ksys::act::BaseProc* proc) const;
    /// Sets the actor the player is riding, or clears it when @a actor is null.
    void setRiddenHorseMaybe(ksys::act::Actor* actor);
    /// Returns whether the player currently owns a horse and can call it.
    bool tryCallHorse(ksys::act::Actor* actor, f32 radius);
    /// Returns the reins model name of the currently owned horse, or nullptr.
    const char* getActiveHorseReinsName();
    /// Returns the saddle model name of the currently owned horse, or nullptr.
    const char* getActiveHorseSaddleName();

    /// Replaces the mane model of the currently owned horse with @a name, created on @a heap.
    bool setOwnedHorseMane(const sead::SafeString& name, sead::Heap* heap);
    /// Replaces the mane model of the currently owned horse, e.g. after buying a new one.
    void buyOwnedHorseMane(const sead::SafeString& name, sead::Heap* heap);
    /// Replaces the reins model of the currently owned horse with @a name, created on @a heap.
    bool setOwnedHorseReins(const sead::SafeString& name, sead::Heap* heap);
    /// Replaces the reins model of the currently owned horse, e.g. after buying a new one.
    void buyOwnedHorseReins(const sead::SafeString& name, sead::Heap* heap);
    /// Replaces the saddle model of the currently owned horse with @a name, created on @a heap.
    bool setOwnedHorseSaddle(const sead::SafeString& name, sead::Heap* heap);
    /// Replaces the saddle model of the currently owned horse, e.g. after buying a new one.
    void buyOwnedHorseSaddle(const sead::SafeString& name, sead::Heap* heap);
    /// Marks the currently owned horse's equipment as changed so that it is respawned.
    bool markOwnedHorseEquipmentChanged();

    /// Returns whether a registered horse (or a dead one, depending on @a use_game_data) has the
    /// given ridden animal type.
    bool hasRegisteredHorseOfRiddenAnimalType(s32 animal_type, bool use_game_data);
    bool hasDeadHorseOfRiddenAnimalType(s32 animal_type, bool use_game_data);

    /// The horse the player owns.
    ksys::act::BaseProcLink& getOwnedHorseLink() { return mOwnedHorseLink; }
    /// The horse the player is currently riding.
    ksys::act::BaseProcLink& getRiddenHorseLink() { return mRiddenHorseLink; }
    /// The horse that is currently active (spawned and registered), if any.
    ksys::act::BaseProcLink& getActiveHorseLink() { return mActiveHorseLink; }

    /// Returns whether a horse is still being created for the current stage generation.
    bool isGenerating();

    /// Returns whether the player's owned horse is still being created.
    bool isCreatingActiveHorse();
    /// Marks the player's owned horse as being created if its creation handle is allocated or has
    /// failed, and returns whether the handle is in use.
    bool setActiveHorseBeingCreated();

    /// Registers @a horse as one of the player's horses and makes it the active horse.
    bool registerAndActivateHorse(HorseBase* horse, const sead::SafeString& user_name, bool flag);
    /// Registers the horse referenced by @a link as an NPC horse (i.e. not the player's horse).
    bool registerNpcHorse(ksys::act::BaseProcLink* link, const sead::SafeString& user_name,
                          bool flag);

    /// Clears the registration slot; used when no horse could be registered.
    void unregisterHorseSlot(s32 slot, bool flag, bool flag2, s32 value);

    /// Clears the registration slot of the player's owned horse if @a proc is that horse.
    void unregisterActiveHorseByActor(ksys::act::BaseProc* proc, bool flag, bool flag2, s32 value);

    /// Handles the horse actor of the player's active horse having been created.
    void onActiveHorseCreated(HorseBase* horse);

    /// Puts the registered horses to sleep before deleteAllActors removes the actors.
    void sleepHorsesForDeleteAllActors(s32 reset_type);
    /// Clears the flag that marks the registered horses as having been put to sleep.
    void clearHorsesSleptFlag();

    /// Adds @a add_sec seconds to the ride time of the owned horse, or of the last ridden horse
    /// when @a use_active_horse is false.
    void addHorseRideTimeSec(s32 add_sec, bool use_active_horse);

    /// Returns whether @a proc is the horse the player currently owns.
    bool isActiveHorse(ksys::act::BaseProc* proc) const;

    /// Returns whether the amiibo with the given uid hash has already been used to register a
    /// horse.
    bool isAmiiboUsed(const sead::SafeString& name) const;
    /// Returns whether the amiibo with the given uid hash still has to be registered as a horse.
    bool isUnregisteredHorseAmiibo(const sead::SafeString& name);
    /// Associates the given (newly created) horse with the amiibo uid hash and records it as one
    /// of the player's horses.
    void registerAmiiboMaybe(HorseBase* horse, const sead::SafeString& name);

    /// Registers the horse as the large horse (ridden animal type 6).
    void registerLargeHorse(HorseBase* horse);
    /// Registers the horse as Zelda's white horse (ridden animal type 3).
    void registerZeldaHorse(HorseBase* horse);

private:
    /// Reads the horse record with the given index from the game data.
    bool readHorseEntry(HorseEntry* entry, s32 index) const;
    bool readHorseEntryFromParam(HorseEntry* entry, s32 index) const;
    void writeHorseEntry(const HorseEntry* entry, s32 index) const;
    void writeDeadHorseEntry(const HorseEntry* entry, s32 index) const;
    void removeDeadHorseEntry(s32 index);

    /// Returns the index of the registered horse with the highest familiarity (ties broken by the
    /// horse gear's top charge number) and writes it to @a out_index.
    bool findBestRegisteredHorseIndex(sead::SafeArray<HorseEntry, 5>& entries, s32* out_index);

    /// Registers a horse from the accessed actor and returns whether registration succeeded.
    bool registerHorse(const ksys::act::ActorLinkConstDataAccess& accessor,
                       const sead::SafeString& user_name, bool flag);
    /// Finalises the registration started by registerHorse() for @a horse.
    void finishHorseRegistration(HorseBase* horse);

    void applyHorseEntryToHorse(HorseBase* horse, Rideable* rideable, const HorseEntry* entry,
                                bool flag);
    void createActiveHorseFromGameData(sead::Heap* heap);
    void createHorse(sead::Heap* heap, bool flag);

    /// The manes and their reduction models, indexed by mane variant.
    static const sead::SafeString sHorseManeLinkNames[2][2];
    /// The mane and its reduction model used by large horses.
    static const sead::SafeString sHorseManeLinkNamesLarge[1][2];

    /// The reins and saddle model names used when respawning the horse that was last ridden.
    static const sead::SafeString sHorseReinsName;
    static const sead::SafeString sHorseReinsName00L;
    static const sead::SafeString sHorseReinsName06;
    static const sead::SafeString sHorseSaddleName;
    static const sead::SafeString sHorseSaddleName00L;
    static const sead::SafeString sHorseSaddleName00S;
    static const sead::SafeString sHorseSaddleName06;

    /// Reins and saddle model names selected by the horse's ridden animal type.
    static const sead::SafeString* const sHorseReinsNames[10];
    static const sead::SafeString* const sHorseSaddleNames[10];

    ksys::act::BaseProcLink mOwnedHorseLink;       // 0x20
    ksys::act::BaseProcLink mRiddenHorseLink;      // 0x30
    ksys::act::BaseProcLink mLargeHorseLink;       // 0x40
    ksys::act::BaseProcLink mZeldaHorseLink;       // 0x50
    ksys::act::BaseProcLink mActiveHorseLink;      // 0x60
    ksys::act::BaseProcLink mNpcHorseLink;         // 0x70
    ksys::act::BaseProcHandle mActiveHorseHandle;  // 0x80
    ksys::act::BaseProcHandle mCreateHorseHandle;  // 0x90
    ksys::act::BaseProcLink mSpawnedHorseLink;     // 0xa0
    ksys::MesTransceiverId mMesTransceiverId;      // 0xb0
    /// Heap used when creating the horse's equipment (mane, reins and saddle) actors.
    sead::Heap* mEquipmentHeap = nullptr;  // 0xc8
    // Index of the player's owned horse in the registered horse records, and the slot of the
    // horse that is currently being registered.
    s32 mOwnedHorseIndex = -1;                                   // 0xd0
    s32 mRegistrationSlot = -1;                                  // 0xd4
    f32 mActiveHorseTraverseDistSq = 40000.0f;                   // 0xd8
    f32 mCreateHorseTraverseDistSq = 40000.0f;                   // 0xdc
    sead::SafeArray<ksys::act::BaseProcLink, 10> mHorseLinks{};  // 0xe0

    // Game data flags, assigned by initHorseGameDataIters().
    ksys::gdt::FlagHandle mHorsePosFlag{};                       // 0x180
    ksys::gdt::FlagHandle mHorseRotYFlag{};                      // 0x184
    ksys::gdt::FlagHandle mHorsePosForMapFlag{};                 // 0x188
    ksys::gdt::FlagHandle mLastRiddenHorsePosFlag{};             // 0x18c
    ksys::gdt::FlagHandle mLastRiddenHorseRotYFlag{};            // 0x190
    ksys::gdt::FlagHandle mHorseExtraChargeNumFlag{};            // 0x194
    ksys::gdt::FlagHandle mLastRiddenHorseExtraChargeNumFlag{};  // 0x198
    ksys::gdt::FlagHandle mHorseFamiliarityFlag{};               // 0x19c
    ksys::gdt::FlagHandle mHorseActiveIndexFlag{};               // 0x1a0
    ksys::gdt::FlagHandle mHorseActorNameFlag{};                 // 0x1a4
    ksys::gdt::FlagHandle mHorseIsLastRiddenOwnedFlag{};         // 0x1a8
    ksys::gdt::FlagHandle mHorseLargeExistsFlag{};               // 0x1ac
    ksys::gdt::FlagHandle mHorseZeldaExistsFlag{};               // 0x1b0

    ksys::gdt::Manager::ReinitSignal::Slot mReinitSlot;  // 0x1b8
    sead::BitFlag16 mFlags;                              // 0x228
    sead::CriticalSection mCriticalSection;              // 0x230
    /// Storage for a HorseCallState; its members are constructed by initHorseCallStateMaybe()
    /// because it is placement-constructed after the manager has been created.
    alignas(8) u8 mCallState[0x50];  // 0x270
};
KSYS_CHECK_SIZE_NX150(HorseMgr, 0x2c0);

/// Returns the reins model name for the given ridden animal type, or the empty string if the
/// type has no reins model.
const sead::SafeString* getHorseReinsNameByType(s32 type);

/// Returns the saddle model name for the given ridden animal type, or the empty string if the
/// type has no saddle model.
const sead::SafeString* getHorseSaddleNameByType(s32 type);

}  // namespace uking::act
