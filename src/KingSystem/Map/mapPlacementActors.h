#pragma once

#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <container/seadTreeMap.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <prim/seadTypedLongBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadMutex.h>
#include <thread/seadReadWriteLock.h>
#include "KingSystem/ActorSystem/actPreActorPool.h"
#include "KingSystem/Effect/eftEffectModelData.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Resource/resModelResourceTextureCache.h"
#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::xlink {
class ActorEffects;
}

namespace ksys::map {

class ActorData;
class MubinIter;
class Object;
class Placement18;
class PlacementActor;
class PlacementAreaMgr;
class PlacementMap;
class PlacementMapMgr;
class PlacementTree;

}  // namespace ksys::map

namespace ksys::act {
class ActorCreator;
}  // namespace ksys::act

namespace ksys::map {

f32 getActorTraverseDist(const sead::SafeString& name, f32 value);
f32 getActorTraverseDistPlus100(const sead::SafeString& name, f32 value);

// TODO: rename
enum class ActorFlag8 {
    MapPassive = 0x1,
    EnemyOrNpcOrActiveOrAreaOrAirWall = 0x2,
    UndispCutOrPreActorXLinkOrChemical = 0x4,
    /// Set for map-passive actors that carry certain tags; ActorData::Flag::MapPassiveOrFlag1
    /// is derived from this bit together with MapPassive.
    Flag1 = 0x8,
    CanGetPouch = 0x10,
    HasCreateOrDeleteLink = 0x20,
    DragonDropItemTarget = 0x40,
    TreeOrBush = 0x80,
};

class PlacementActor {
public:
    // TODO: not decompiled yet; their function-list rows (0x7100d4d998, ~PlacementActor at
    // 0x7100d4dab8 and update at 0x7100d4db08) are still unnamed and calls to them are checked
    // as wildcards. A later task should implement and name them.
    PlacementActor(ActorData* data, sead::Heap* heap);
    ~PlacementActor();

    /// Rebuilds the placement actor's matrix from the object's transform.
    void update();

    /* 0x00 */ sead::ListNode mListNode;  // 0x00
    /* 0x10 */ ksys::xlink::ActorEffects* mActorEffects{};
    /* 0x18 */ gsys::Model* mModel{};
    /* 0x20 */ sead::Matrix34f mMtx;
    /* 0x50 */ Object* mObject{};
    /* 0x58 */ f32 _58 = 3.4028235e38f;
    /* 0x5c */ u32 _5c{};
    /* 0x60 */ bool _60{};
};
KSYS_CHECK_SIZE_NX150(PlacementActor, 0x68);

class ActorData {
public:
    /// Returns the state used to decide when the actor's model is loaded.
    s32 getModelLoadState() const;

    enum class Flag {
        MapPassive = 0,
        /// Set while the actor data is part of the first traverse result set.
        TraverseResult0 = 1,
        /// Set while the actor data is part of the second traverse result set.
        TraverseResult1 = 2,
        /// Set once the actor's model load has been requested by PlacementMgr::loadModel.
        ModelLoadRequested = 3,
        /// Required, together with MassRendererModelReady, for MassRenderer to instance the actor.
        MassRendererReady = 4,
        /// Set while the actor data lies in the traverse area that is currently being processed.
        InTraverseArea = 5,
        MassRendererModelReady = 6,
        _7 = 7,
        MapConstActive = 8,
        TraverseDist200 = 9,
        TraverseDist400 = 10,
        TraverseDist800 = 11,
        TraverseDistReset = 12,
        TraverseDist2000 = 13,
        TraverseDist4000 = 14,
        /// Set for dynamically placed map actors: MapDynamicPassive/Item profiles, EffectLocater
        /// under MapConstPassive and MapConstActive actors carrying the relevant tag.
        IsDynamicMapActor = 15,
        /// Set for every actor by default; cleared for MapConstPassive actors.
        MapActive = 16,
        RevivalEnable = 17,
        RevivalForUsed = 18,
        RevivalForDrop = 19,
        RevivalRandom = 20,
        RevivalBloodyMoon = 21,
        RevivalUnderGodTimeOrNoneForUsed = 22,
        EnableRemainsScene = 23,
        /// Set when the actor has the EnableFlashback tag.
        EnableFlashback = 24,
        EnemyOrNpc_DisableFlashback = 25,
        /// Set for actors whose name starts with "Obj_Tree".
        IsObjTree = 26,
        LimitYDiff = 27,
        IsGrassCut = 28,
        HasFar = 29,
        Fairy = 30,
        UnderGodForest = 31,

        EnemyOrNpc = 32,
        MapConstPassive = 33,
        RandomCreateNotRain = 34,
        /// Set when the actor has tag 0x3a9eeaa6 (read by Actor::actorHpStuff).
        HasTag3A9EEAA6 = 35,
        MessageDialogViewBoard = 36,
        /// Area culling is enabled for the actor; cleared by the DisableAreaCulling tag.
        EnableAreaCulling = 37,
        NpcOrNonGanonAndNonGuardianEnemy = 38,
        IgnoreBoundingAtAreaCulling = 39,
        _40 = 40,
        EnemyHuge = 41,
        Enemy = 42,
        /// Set when the actor has the IgnoreIsHide tag.
        IgnoreIsHide = 43,
        EnemyLookOrGrassCutTagOrFirePillarOrDgnWater = 44,
        _45 = 45,
        MapPassiveOrFlag1 = 46,
        /// Skip the actor when updating traverse/load distances.
        SkipTraverse = 47,
        /// Set when the object's "OnlyOne" parameter is true; its transform is saved instead.
        OnlyOne = 48,
        SheikSensorTargetDeadOrAlive = 49,
        Dragon = 50,
        TreeOrBush = 51,
        GuardianC = 52,
        _53 = 53,
        HasStopTimerFlag = 54,
        AllRadarOrZukanActor = 55,
        NoCreateForStackLink = 56,
        OnLowTree = 57,
        _58 = 58,
        _59 = 59,
        _60 = 60,
        _61 = 61,
        _62 = 62,
        _63 = 63,
    };

    sead::TypedLongBitFlag<64, Flag, sead::Atomic<u32>> mFlags;  // 0x00
    sead::TypedBitFlag<ActorFlag8, u8> mActorFlags8;             // 0x08
    u8 mSpawnState = 0;                                          // 0x09
    u8 mModelState = 0xFF;                                       // 0x0a
    u8 mState = 0;                                               // 0x0b
    u8 _0c[4];                                                   // 0x0c
    ksys::res::Resource* mResource1 = nullptr;                   // 0x10
    ksys::res::Resource* mResource2 = nullptr;                   // 0x18
    ksys::res::ModelTextureBinding mTextureBinding;              // 0x20
    ksys::res::ModelResourceTextureCache mTextureCache;          // 0x58
    ksys::res::ResDerived mResDerived;                           // 0x88
    f32 mTraverseDist = 0.0f;                                    // 0xd8
    /// Model scale, initialised to (1, 1, 1).
    sead::Vector3f mScale;  // 0xdc
    /// Extra distance added to the actor's traverse distance.
    f32 mTraverseDistOffset;                             // 0xe8
    u8 _ec[4];                                           // 0xec
    PlacementActor* mPlacementActor = nullptr;           // 0xf0
    ksys::eft::EffectModelData* mEffectModel = nullptr;  // 0xf8
    /// Display distance used by PlacementObj::getDispDistanceComplex.
    f32 mDispDistance;                     // 0x100
    f32 mLookAtOffsetY;                    // 0x104
    f32 mCursorOffsetY;                    // 0x108
    f32 mBoundingForTraverse;              // 0x10c
    f32 mAabbNorm;                         // 0x110
    f32 mAabbMaxY;                         // 0x114
    sead::Vector3f mSavedTranslate;        // 0x118
    sead::Vector3f mSavedRotate;           // 0x124
    sead::Vector3f mSavedScale;            // 0x130
    u8 _13c[4];                            // 0x13c
    void* mX_140 = nullptr;                // 0x140
    sead::FixedSafeString<64> mActorName;  // 0x148
};
KSYS_CHECK_SIZE_NX150(ActorData, 0x1A0);

class PlacementActors {
public:
    /// Index of a dragon's placement object in mDragons.
    enum class Dragon : s32 {
        Fire = 0,
        Ice = 1,
        Electric = 2,
    };

    PlacementActors(sead::Heap* heap, act::ActorCreator* actor_creator, s32 num_objs,
                    sead::Heap* debug_heap);

    u32 getNumStaticObjs() const;
    Object* getStaticObj_2(s32 idx) const;
    Object* getStaticObj_1(int object_idx);
    Object* getStaticObj(int object_idx);
    /// Whether any actor data entry is still in use (its resource has not been released yet).
    bool isAnyActorDataInUse() const;
    /// Consumes mDeletedActorObjs and restores their static compound instances.
    void updateDeletedActorObjects();
    bool doSpawn(Object* obj, bool x, bool y);
    bool spawnActor(Object* obj);
    void placeObject(Object* obj);
    bool spawnGenGroupActor(Object* obj, Object* group_obj);
    void threadSpawnGenGroupActors(const sead::Vector3f& pos, sead::PtrArray<Object>* objects);
    void threadFn_x2_a(const sead::Vector3f& pos, sead::PtrArray<Object>* objects);
    void createActorModel(ActorData* data);
    void createEffectModel(ActorData* data);
    void updateActorModels();
    void freeObjects();
    void resetGroup(int group_idx);
    s32 getNumGroups() const;
    int getNumObjs(int group_idx) const;
    int getStaticNumInUse();
    void setNumInUseForStaticGroup(int num);
    Object* getObj(int group_idx, int object_idx);
    PlacementMap* getMapNextGroup(int group_idx);
    Object* getStaticObj_0(int object_idx);
    s32 allocGroupForDynamicMap(PlacementMap* pmap);

    Object* allocAndInitObj(int group, PlacementMapMgr* mgr, const char* unit_config_name,
                            MubinIter* iter, u8 idx, bool x);
    s32 findOrInsertActorData(const char* name);
    void reinitActorDataEntryForTreeBuild();
    void parseLinks(Object* obj, s32 x, s32 first_idx, s32 num_objs, sead::Heap* heap);
    bool buildGenGroup(Object* obj, sead::Heap* heap);
    f32 getMaxTraverseDistForGenGroupRecursively(Object* obj, sead::PtrArray<Object>* objects);
    void addAllLinkedActorsToGenGroupRecursively(Object* obj, sead::PtrArray<Object>* objects,
                                                 sead::PtrArray<Object>* map_passive, f32 max_dist);
    void rebuildTree(PlacementTree* tree);

    void deleteActorData(ActorData* data);
    s32 initActorDataEntry(ActorData* data, const char* name);

    /// Records @a obj as an object whose actor was removed; the recorded objects are consumed by
    /// updateDeletedActorObjects on the next frame.
    void addDeletedActorObject(Object* obj);

    void removeInnerData1();
    bool removeInnerData2();
    void clearActorDataAndObjects();
    void checkResLoadStartedAndFailed();
    void releaseEffectModel(ActorData* data);

    virtual ~PlacementActors();

    sead::Heap* mHeap;                 // 0x08
    sead::Heap* mDebugHeap;            // 0x10
    act::ActorCreator* mActorCreator;  // 0x18
    Placement18* mP18;                 // 0x20
    sead::ReadWriteLock mLock;         // 0x28
    PlacementAreaMgr* mAreaMgr;        // 0xe0
    s32 mInnerDataIdx;                 // 0xe8
    u8 _ec[4];                         // 0xec
    act::PreActorPool* mPreActorPool;  // 0xf0
    /// Placement objects whose actor has been removed (deleted or converted into a pre-actor),
    /// consumed by the per-frame update to restore their static compound instance.
    Object* mDeletedActorObjs[0x400 / sizeof(Object*)];  // 0xf8
    sead::Mutex mMutex;                                  // 0x4f8
    sead::SafeArray<ActorData, 6000> mActorData;         // 0x538
    sead::FixedTreeMap<u32, s16, 6000> mActorDataMap;    // 0x261b38
    s32 mActorDataMapSize;                               // 0x2a8058
    u8 _2a805c[4];                                       // 0x2a805c
    sead::OffsetList<PlacementActor> mActorModels;       // 0x2a8060
    sead::Mutex mEffectModelMutex;                       // 0x2a8078
    /// Placement objects of the three dragons, indexed by Dragon.
    Object* mDragons[3];  // 0x2a80b8
};
KSYS_CHECK_SIZE_NX150(PlacementActors, 0x2A80D0);

}  // namespace ksys::map
