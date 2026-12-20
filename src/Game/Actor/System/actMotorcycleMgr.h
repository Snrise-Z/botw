#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>

#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/NavMesh/physNavMeshGoalQuery.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class CapsuleRigidBody;
class InstanceSet;
class RayCastBodyQuery;
class RigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace uking {

/// The five carried-item hashes that feed the motorcycle energy calculation together with the
/// energy they produce.
struct MotorcycleEnergy {
    u32 item_hashes[5];  // 0x00
    f32 energy = 0;      // 0x14
};
KSYS_CHECK_SIZE_NX150(MotorcycleEnergy, 0x18);

class MotorcycleMgr {
    MotorcycleMgr() = default;
    SEAD_SINGLETON_DISPOSER(MotorcycleMgr)

public:
    virtual ~MotorcycleMgr();

    void setMotorcycleEnergyIter(ksys::gdt::Manager::ReinitEvent* event);

    /// Applies the energy that was queued by a previous demo.
    void applyPendingEnergy();

    f32 getPendingEnergy() const { return mPendingEnergy; }

    f32 getEnergy() const { return mEnergy; }

    /// Returns the energy value including the bonus granted by the given carried item.
    f32 calcMotorcycleEnergyWithExtraItem(const sead::SafeString& item);

    /// Returns the energy granted by the items currently carried by the player.
    f32 calcMotorcycleEnergyFromCarriedItems();

    /// Computes the energy granted by the five item hashes, caches the hashes and the result on
    /// the manager and writes the energy to @a energy.
    f32 calcMotorcycleEnergyFromItemHashes(MotorcycleEnergy* energy);

    /// @return whether @a actor is the player that is currently riding the motorcycle.
    bool checkIsActorRidingMotorcycle(ksys::act::Actor* actor);

    /// Reads the carried items from the player's carry box and queues their energy.
    /// @param num_items  Set to the number of non-fairy carried items, if not null.
    /// @param num_fairies  Set to the number of carried fairy materials, if not null.
    /// @return whether any energy was queued.
    bool setPendingEnergyFromCarryBox(s32* num_items, s32* num_fairies);

    /// Returns whether @a pos may be used to spawn the motorcycle, considering the area the player
    /// is in and the climate at @a pos.
    bool isAllowed(const sead::Vector3f& pos, uking::act::IPlayer* player);

    /// Starts a nav mesh query for a spawn position if the manager is not already busy.
    bool checkAndStartQueryNavMesh(uking::act::IPlayer* player);

    /// @return whether the Master Cycle Zero actor currently exists.
    bool hasMotorcycle() const;

    /// @return whether the Master Cycle Zero actor has been spawned.
    bool isMotorcycleActive() const { return mIsMotorcycleActive; }

    /// Writes the motorcycle's main body matrix to @a mtx.
    /// @return whether the motorcycle exists.
    bool getMotorcycleMainBodyMtx(sead::Matrix34f* mtx);

    /// Writes the motorcycle's position to @a out.
    /// @return whether the motorcycle exists.
    bool getMotorcyclePos(sead::Vector3f* out);

    /// Plays the sound that announces the spawn position the player is currently looking at.
    void playAppearPointSounds();

    /// Searches for a spawn position in front of @a player and stores it on the manager.
    /// @return whether the position may be used to spawn the motorcycle.
    bool prepareNewSpawn(uking::act::IPlayer* player);

    /// Sets ActorFlag::IsExcludedFromEvents on the motorcycle actor.
    void setMotorcycleExcludedFromEvents();

    /// Forwards the event join request @a request to the motorcycle actor.
    void forwardEventJoinRequestToMotorcycle(void* request);

    /// @return whether @a actor is the motorcycle actor referenced by the manager.
    bool isMotorcycle(ksys::act::Actor* actor);

    /// @return whether gauge animation frames saved by the energy meter screen are available.
    bool hasSavedGaugeAnimFrames() const { return mHasSavedGaugeAnimFrames; }
    f32 getSavedGaugeEnergyAnimFrame() const { return mSavedGaugeEnergyAnimFrame; }
    f32 getSavedGaugeHoldingAnimFrame() const { return mSavedGaugeHoldingAnimFrame; }
    /// Saves the gauge animation frames shown by the energy meter screen.
    void saveGaugeAnimFrames(f32 energy_frame, f32 holding_frame) {
        mSavedGaugeEnergyAnimFrame = energy_frame;
        mSavedGaugeHoldingAnimFrame = holding_frame;
        mHasSavedGaugeAnimFrames = true;
    }
    /// Marks the saved gauge animation frames as consumed.
    void clearSavedGaugeAnimFrames() { mHasSavedGaugeAnimFrames = false; }

private:
    /// Whether the nav mesh spawn query has been submitted and is being processed.
    enum class SpawnQueryState : u8 {
        Idle = 0,
        Querying = 1,
        Spawned = 2,
        Failed = 3,
    };

    /// Sends the spawn matrix to the effect that marks the spawn position.
    void effectFadeXLink();

    /// Builds the spawn matrix from the spawn position, the ground normal and the camera direction
    /// and writes it to @a mtx.
    void calcSpawnMtx(sead::Matrix34f* mtx);

    /// Submits a nav mesh query that looks for a spawn position around @a spawn_pos.
    /// @return whether the query was submitted.
    bool startSpawnNavMeshQuery(const sead::Vector3f& spawn_pos, uking::act::IPlayer* player);

    /// Ray casts from the spawn query position towards the ground to find the spawn position.
    /// Writes the hit position to @a hit_pos and the hit normal to @a hit_normal.
    bool spawnMotorcycle_x(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                           ksys::phys::RayCastBodyQuery* cast);

    /// Builds an orthonormal basis from @a normal (the ground normal) and @a dir (the camera
    /// direction). Writes the forward axis to @a forward, the second axis to @a side and the
    /// up axis to @a normal.
    bool spawnMotorcycle_x_1(sead::Vector3f* forward, sead::Vector3f* side, sead::Vector3f* normal,
                             const sead::Vector3f& dir);

    /// Casts a ray around the spawn position along @a dir to check that the space is clear.
    bool spawnMotorcycle_x_0(const sead::Vector3f& pos, const sead::Vector3f& extent,
                             const sead::Vector3f& offset, ksys::phys::RayCastBodyQuery* cast);

    /// Casts the motorcycle chassis around @a pos to check that the spawn space is clear.
    /// @a instance_set provides the system group handler to use, if it is not null.
    bool isSpawnSpaceClear(const sead::Vector3f& pos, sead::Vector3f* dir, sead::Vector3f* normal,
                           ksys::phys::InstanceSet* instance_set);

    /// Casts a sphere around the spawn position to check that there is no obstacle.
    /// @a instance_set provides the system group handler to use, if it is not null.
    bool spawnMotorcycle_x_6(const sead::Vector3f& pos, sead::Vector3f* dir,
                             ksys::phys::InstanceSet* instance_set);

    /// Casts a ray in front of the player to find a spawn position. Writes the position to
    /// @a out_pos and the ground normal to @a out_normal.
    /// @return whether the spawn position is prohibited (a wall was hit or no ground was found).
    bool findSpawnPosInFrontOfPlayer(sead::Vector3f* out_pos, sead::Vector3f* out_normal);

    /// The handle of the spawn preview sound, which shares its storage with the last word of
    /// mSpawnMarkerEffect and the spawn query word that follows it.
    xlink2::HandleSLink& previewSLink() {
        return reinterpret_cast<xlink2::HandleSLink&>(mSpawnMarkerEffect.words[4]);
    }

    ksys::act::BaseProcLink mProcLink;  // 0x28
    f32 mEnergy = 1000.0f;              // 0x38
    u32 mEnergyFlags = -1;              // 0x3c
    // Reinitializes the energy game data parameter when the game data is reset.
    ksys::gdt::Manager::ReinitSignal::Slot mReinitSlot{
        this, &MotorcycleMgr::setMotorcycleEnergyIter};  // 0x40

    /// The item hashes of the last energy calculation and its result, cached so that repeated
    /// calculations with the same carried items do not look up the actor parameters again.
    MotorcycleEnergy mSavedEnergy{};  // 0xb0
    f32 mPendingEnergy = 0;           // 0xc8

    /// The motorcycle chassis rigid body, used for the spawn space casts.
    ksys::phys::CapsuleRigidBody* mBody = nullptr;  // 0xd0

    /// The nav mesh query that looks for a spawn position.
    ksys::phys::NavMeshGoalQuery* mQuery = nullptr;  // 0xd8

    ksys::act::BaseProcHandle mProcHandle;               // 0xe0
    sead::Matrix34f mSpawnMtx = sead::Matrix34f::ident;  // 0xf0
    /// The player position when the spawn query was started, used as the cast origin.
    sead::Vector3f mPlayerPos = sead::Vector3f::zero;  // 0x120
    /// The spawn position the motorcycle is spawned at.
    sead::Vector3f mSpawnPos{0.0f, 0.0f, 0.0f};  // 0x12c
    /// The ground normal at the spawn position.
    sead::Vector3f mSpawnNormal{0.0f, 0.0f, 0.0f};  // 0x138

    u32 _144;  // 0x144

    /// The spawn-marker effect and the preview sound event's handle. The constructor zeroes the
    /// whole region as words, so the raw view is exposed as well.
    union SpawnMarkerEffect {
        eft::Effect effect;
        u64 words[5];

        SpawnMarkerEffect() : words{} {}
        ~SpawnMarkerEffect() {}
    };
    SpawnMarkerEffect mSpawnMarkerEffect;  // 0x148
    u32 _170 = 0;                          // 0x170
    u32 _174;                              // 0x174
    u8 _178 = 0;                           // 0x178
    /// Set when a spawn position has been previewed and its sound still has to be played.
    u8 mAppearPointDecidePending = 0;  // 0x179
    /// Whether the "BikeAppearPointDecide" sound should be played.
    u8 mAppearPointDecideSoundEnabled = 1;  // 0x17a
    /// Set while the Master Cycle Zero actor has been spawned.
    bool mIsMotorcycleActive = false;  // 0x17b
    u8 _17c = 0;                       // 0x17c
    /// Set by findSpawnPosInFrontOfPlayer when the spawn position is on a water contact layer.
    bool mSpawnPosOnWaterMaybe = false;                        // 0x17d
    SpawnQueryState mSpawnQueryState = SpawnQueryState::Idle;  // 0x17e
    /// Whether the spawn position and area allow the motorcycle to be spawned.
    /// 0 means allowed, 1 means prohibited and -1 means no spawn position was found.
    s8 mSpawnUsabilityState = -1;  // 0x17f
    /// Set while the gauge animation frames below hold values saved by the energy meter screen.
    bool mHasSavedGaugeAnimFrames = false;  // 0x180
    /// Gauge "meter" frame saved by the energy meter screen.
    f32 mSavedGaugeEnergyAnimFrame = -1.0f;  // 0x184
    /// Gauge "holding" frame saved by the energy meter screen.
    f32 mSavedGaugeHoldingAnimFrame = -1.0f;  // 0x188
    f32 _18c = -1.0f;                         // 0x18c
};
KSYS_CHECK_SIZE_NX150(MotorcycleMgr, 0x190);

}  // namespace uking
