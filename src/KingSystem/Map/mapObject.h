#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
class BaseProcInitializer;
class BaseProcCreateTask;
}  // namespace ksys::act

namespace ksys::map {

class ObjectLinkData;
struct ObjectLink;
struct ObjectLinkArray;
class LinkTag;

class Object {
public:
    // TODO: rename
    enum class Flag0 : u32 {
        /// Set while the object should have its static compound instance enabled; consumed by
        /// PlacementActors once the object has been placed.
        StaticCompoundInstanceEnableRequested = 0x1,
        MapPassiveSpawnRequested = 0x2,
        ActorSpawnRequested = 0x4,
        /// Set while the object is registered with the mass renderer (MassRenderer).
        MassRendererEnabled = 0x8,
        /// Set when the object lies inside a ForestRenderer group (the Lost Woods region);
        /// such objects are rendered by the forest renderer instead of the mass renderer.
        UnderGodForest = 0x10,
        HasLinkTag = 0x20,
        LinkTagResolved = 0x40,
        ActorSpawned = 0x80,
        LinkFlagSet = 0x100,
        ActorCreated = 0x200,
        Revival = 0x400,
        /// Set on map-const-passive objects that must be excluded from their static compound.
        IgnoreStaticCompound = 0x800,
        /// Set on objects that must not be given a static compound entry when the entries of a
        /// map are assigned (see PlacementMap::updateObjectCollisionAndId).
        SkipStaticCompound = 0x1000,
        SpawnDisabled = 0x2000,
        DynamicGroupActor = 0x4000,
        /// Set on enemy/NPC objects while deleteAllActors is deleting all actors for a reset.
        ResetPending = 0x8000,
        GenGroupSpawnInProgress = 0x10000,
        /// Set on objects that PlacementMgr has registered for removal.
        IsRegistered = 0x20000,
        /// Set while the object is registered with the forest renderer (ForestRenderer).
        ForestRendererEnabled = 0x40000,
        /// Set on objects that belong to a ForestRenderer group and are therefore registered
        /// with the forest renderer rather than the mass renderer.
        IsForestRendererObject = 0x80000,
        RevivalLink = 0x100000,
        StaticCompoundInstanceEnabled = 0x200000,
        LinkRevival = 0x400000,
        /// Set from the "IsLazyTraverse" placement parameter.
        IsLazyTraverse = 0x1000000,
        PendingDelete = 0x2000000,
        /// Set on an object linked by a Create/MtxCopyCreate link while the link tag requests
        /// its creation.
        CreateLinkRequested = 0x10000000,
        /// Set on an object linked by a Delete link while the link tag requests its deletion.
        DeleteLinkRequested = 0x20000000,
        PendingRelease = 0x4000000,
        SpawnSkipped = 0x40000000,
        ActorSpawnPending = 0x80000000,
        ResetOnUnlinkFailed = LinkFlagSet | SpawnDisabled,
        ResetOnUnlink = MapPassiveSpawnRequested | ActorSpawnRequested | ActorSpawned |
                        LinkFlagSet | ActorCreated | Revival | SpawnDisabled,
        RevivalFlags = Revival | LinkRevival,
        TraverseFlags = RevivalFlags | RevivalLink,
        ResetOnSpawnFailed = MapPassiveSpawnRequested | ActorSpawnRequested | LinkFlagSet |
                             SpawnDisabled | ActorSpawnPending,
        /// Spawn and revival flags cleared on the air-octa platforms that a reset restores.
        RespawnFlags = MapPassiveSpawnRequested | ActorSpawnRequested | ActorSpawned | Revival |
                       RevivalLink | LinkRevival,
        ResetOnFreed = ResetOnUnlink | TraverseFlags | HasLinkTag | LinkTagResolved |
                       DynamicGroupActor | PendingDelete | PendingRelease | SpawnSkipped |
                       ActorSpawnPending,
        /// Cleared on a dragon's placement object when auto placement moves the dragon to a new
        /// position, so that the dragon is spawned again at that position.
        RespawnDragon = ActorSpawnRequested | ActorSpawned | Revival | RevivalLink,
    };

    enum class Flag {
        IsLinkTag = 0x1,
        IncrementSave = 0x2,
        IsLinkTagNAndOrNOr = 0x4,
        /// Set on a link tag whose revival game data flag is inherited from the object linked
        /// to it with a CopyWaitRevival link; such an object must not write its own flag.
        IsRevivalFlagInherited = 0x8,
        ShapeCapsuleOrCylinder = 0x10,
        SheikSensorTargetDeadOrAlive = 0x20,
        UnderGodForest = 0x40,
        UnderGodForestOff = 0x80,
        CreateNotRain = 0x100,
        ActorCreated = 0x200,
        HasTraversePos = 0x400,
        HasUniqueName = 0x800,
        IsCreateSharpWeapon = 0x1000,
        /// Set on map-const objects whose actor keeps its own physics bodies in the world instead
        /// of being merged into the static compound instance; read by the MapConst*Base classes.
        KeepPhysicsActive = 0x2000,
        /// Set when a map-passive object is kept active because of a Freeze or SyncLink link.
        HasFreezeOrSyncLink = 0x4000,
        // TODO: rename this. This name is too long...
        IsTurnActorBowChargeAndHasBasicSigLink = 0x8000,
    };

    enum class HardModeFlag {
        ActorCreated = 0x1,
        /// This actor only spawns in master mode (hard mode).
        IsHardModeActor = 0x2,
        /// This actor only spawns during the One-Hit Obliterator (Ichigeki/一撃) challenge.
        IsOneHitChallengeActor = 0x4,
        /// This actor does not rank up in master mode.
        DisableRankup = 0x8,
    };

    Object();
    ~Object();

    void initData(MubinIter* iter, u8 idx, u32 actor_data_idx, ActorData* data);
    void initTraverseDist(ActorData* data);
    void free();

    void registerBaseProc(act::BaseProc* proc);
    void setBaseProcDirect(act::BaseProc* proc);
    void onBaseProcCreated(act::BaseProc* proc);
    act::BaseProc* tryGetProc(bool force);
    void unlinkProc(bool force);

    bool getActorWithAccessor(act::BaseProcAccessor& accessor);
    act::Actor* tryGetActor(bool force);
    act::Actor* getActor();

    LinkTag* tryGetLinkTag(bool force);

    bool isEnemyOrNpcOrActiveOrMapPassive() const;
    bool isFlags8Cleared() const;
    bool isNpcOrActiveOrMapPassiveOrFlag1() const;
    bool isMapPassive(const PlacementActors* pa) const;
    bool isEnemyOrNpc(const PlacementActors* pa) const;
    bool isRevivalGameDataFlagOn() const;
    bool checkActorDataFlag(const PlacementActors* pa, ActorData::Flag flag) const;
    bool checkTraverseFlags() const;
    bool checkRevivalFlag(ActorData::Flag bit) const;

    void setRevivalFlagValueIf(ActorData::Flag bit, bool value);
    void setRevivalFlagValue(bool value);
    void setFieldATrue();

    sead::Vector3f getScale() const;
    sead::Vector3f getRotate() const;
    /// Stubbed out in release builds; the implementation returns a null pointer.
    void* stubbed(bool);
    void setTranslate(const sead::Vector3f& translate);
    void setTraverseDist(f32 dist);

    f32 getDispDistanceMultiplier() const {
        f32 mult = 1.0;

        if (act::ActorDebug::instance() != nullptr)
            mult = act::ActorDebug::instance()->mDispDistanceMultiplier;

        return mult;
    }

    void getTraversePosAndLoadDistance(sead::Vector3f* traverse_pos, f32* load_dist) const;
    f32 getDispDistance(const PlacementActors* pa, bool get_diameter, bool ignore_radius) const;
    f32 getDispDistance(const ActorData* data, bool get_diameter, u32 unused,
                        bool ignore_radius) const;
    f32 getDispDistance(bool get_diameter = false, bool ignore_radius = false) const;
    /// Returns the display distance that accounts for the object's LOD model, display distance
    /// multiplier and animation/effect data.
    f32 getDispDistanceComplex() const;
    f32 getTraverseDist(const ActorData* data, bool get_diameter, u32 unused,
                        bool ignore_radius) const;
    f32 getTraverseDistForLOD() const;

    const char* getUnitConfigName() const;
    const char* getUnitConfigNameFromByaml() const;
    void getUniqueName(const char** out) const;
    /// Writes this object's placement name and unique name to the given strings.
    void getNameAndUniqueName(sead::BufferedSafeString* placement_name,
                              sead::BufferedSafeString* unique_name) const;

    Object* findPlacementLODLinkObject(const PlacementActors* unused) const;
    Object* findPlacementLODLinkObject_0(const PlacementActors* unused) const;
    /// Returns the object targeted by this object's PlacementLOD link, looking the link up in the
    /// link data instead of in the links pointing to this object.
    Object* getPlacementLODLinkObj_0() const;

    const char* getHashIdStringDebug() const;
    const char* getHashIdStringDebug_0() const;

    bool isValidAtCurrentTimeAndWeather() const;
    /// Returns whether linked revival applies to this object.
    bool shouldRevive() const;

    bool hasGenGroup() const;
    void spawnGenGroupActorsIfNeeded(Object* obj);

    void* getRails() const;
    void* getRails_0() const;
    bool setupTargetLinks(Object* src, ObjectLink* link, sead::Heap* heap);
    bool allocLinkData(sead::Heap* heap);
    void incrementLinkNum();
    void decrementLinkNum();
    bool checkCreateOrDeleteLinkObjRevival() const;

    bool shouldSkipSpawn() const;
    bool shouldSkipSpawn_(bool x) const;

    bool getForSaleLink() const;
    bool shouldSpawn();
    /// Checks whether this object should spawn at @a position, writing the display-distance
    /// result and distance to the optional output parameters.
    bool shouldSpawnAtPosition(const sead::Vector3f& position, bool* out, f32* out_dist);
    /// Returns the extra display distance used for trees and objects on low trees.
    f32 getExtraDispDistance() const;

    bool checkRevivalMaybe(bool x) const;
    void clearLinks(ObjectLinkArray* links);

    // TODO:
    void initRevivalGameDataFlagAndMiscFlags(ActorData* data, bool zero);
    f32 getLoadDistance(bool get_diameter) const;
    Object* findSrcLODLinkObject() const;

    const auto& getFlags0() const { return mFlags0; }
    auto& getFlags0() { return mFlags0; }
    void setFlags0(Flag0 bit) { mFlags0.set(bit); }
    void resetFlags0(Flag0 bit) { mFlags0.reset(bit); }
    const auto& getFlags() const { return mFlags; }
    auto& getFlags() { return mFlags; }
    const auto& getActorFlags8() const { return mActorFlags8; }
    auto& getActorFlags8() { return mActorFlags8; }
    const auto& getHardModeFlags() const { return mHardModeFlags; }
    auto& getHardModeFlags() { return mHardModeFlags; }

    auto getActorDataIdx() const { return mActorDataIdx; }
    auto getIdx() const { return mIdx; }
    auto getId() const { return mId; }
    void setId(u16 id) { mId = id; }
    void setFadeCounter(u8 counter) { mFadeCounter = counter; }
    auto getStaticCompoundActorId() const { return mStaticCompoundActorId; }
    void setStaticCompoundActorId(s16 id) { mStaticCompoundActorId = id; }

    const ActorData& getActorData() const {
        return PlacementMgr::instance()->mPlacementActors->mActorData[mActorDataIdx];
    }

    u8 getNumLinksPointingToMe() const { return mNumLinksPointingToMe; }

    const MubinIter& getMubinIter() const { return mMubinIter; }
    MubinIter& getMubinIter() { return mMubinIter; }
    act::BaseProc* getProc() const { return mProc; }
    ObjectLinkData* getLinkData() const { return mLinkData; }

    gdt::FlagHandle getRevivalGameDataFlagHash() const { return mRevivalGameDataFlagHash; }
    u32 getHashId() const { return mHashId; }

    const sead::Vector3f& getTranslate() const { return mTranslate; }

    auto getTraverseDistInt() const { return mTraverseDistInt; }

private:
    sead::TypedBitFlag<Flag0, sead::Atomic<u32>> mFlags0;
    u16 mActorDataIdx = 0xffff;
    sead::TypedBitFlag<Flag, u16> mFlags;
    u8 mIdx = 0;
    u8 mNumLinksPointingToMe = 0;
    sead::TypedBitFlag<ActorFlag8, u8> mActorFlags8;
    /// Per-frame appear fade progress used by the mass renderer; 0xff means the object is
    /// fully faded in.
    u8 mFadeCounter = 0xff;
    u16 mId = 0;
    s16 mStaticCompoundActorId = -1;
    void* mSrcLODLinkObject = nullptr;        // 0x10
    void* mDstLODLinkObject = nullptr;        // 0x18
    void* mPlacementLODLinkObject = nullptr;  // 0x20
    MubinIter mMubinIter;
    act::BaseProc* mProc = nullptr;
    ObjectLinkData* mLinkData = nullptr;
    gdt::FlagHandle mRevivalGameDataFlagHash = gdt::InvalidHandle;
    void* mForSaleLinkObject = nullptr;  // 0x50
    u32 mHashId = 0;
    sead::Vector3f mTranslate;
    f32 mTraverseDist = 0.0;
    u16 mTraverseDistInt = 0;
    sead::TypedBitFlag<HardModeFlag, u8> mHardModeFlags;
};
KSYS_CHECK_SIZE_NX150(Object, 0x70);

bool isLinkTagNAndOrNOr(const sead::SafeString& name);
/// Returns whether the given world position is inside water.
bool isInWater(const sead::Vector3f& pos);
/// Returns whether the given world position is under water.
bool isUnderWater(const sead::Vector3f& pos);
bool isFlagSet(bool* out, bool debug, const Object* obj);
gdt::FlagHandle getLinkTagRevivalGameDataFlagHash(const sead::SafeString& name, Object* obj,
                                                  bool* out);
bool getLinkTagSaveFlagName(sead::BufferedSafeString* out_name, const char** out, Object* obj);

const char* getIsGetPrefix();
bool checkIsGetSameGroupActorName(const sead::SafeString& name, bool debug);
bool checkIsGet(const sead::SafeString& name, bool debug);
bool checkIsGet_0(const sead::SafeString& name, bool debug);
void setIsGetSameGroup(const sead::SafeString& name, bool value, bool debug);
void setIsGetFlagEx(const sead::SafeString& name, bool value, bool debug);
void setIsGetFlagEx_0(const sead::SafeString& name, bool value, bool debug);

}  // namespace ksys::map
