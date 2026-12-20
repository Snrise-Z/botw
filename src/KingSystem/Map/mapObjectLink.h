#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcAccessor;
}  // namespace ksys::act

namespace ksys::map {

class GenGroup;
class Object;
class PlacementActors;
class Rail;

enum class MapLinkDefType {
    BasicSig = 0,
    AxisX = 1,
    AxisY = 2,
    AxisZ = 3,
    NAxisX = 4,
    NAxisY = 5,
    NAxisZ = 6,
    GimmickSuccess = 7,
    VelocityControl = 8,
    BasicSigOnOnly = 9,
    Remains = 10,
    DeadUp = 11,
    LifeZero = 12,
    Stable = 13,
    ChangeAtnSig = 14,
    Create = 15,
    Delete = 16,
    MtxCopyCreate = 17,
    Freeze = 18,
    ForbidAttention = 19,
    SyncLink = 20,
    CopyWaitRevival = 21,
    OffWaitRevival = 22,
    Recreate = 23,
    AreaCol = 24,
    SensorBlind = 25,
    ForSale = 26,
    ModelBind = 27,
    PlacementLOD = 28,
    DemoMember = 29,
    PhysSystemGroup = 30,
    StackLink = 31,
    FixedCs = 32,
    HingeCs = 33,
    LimitHingeCs = 34,
    SliderCs = 35,
    PulleyCs = 36,
    BAndSCs = 37,
    BAndSLimitAngYCs = 38,
    CogWheelCs = 39,
    RackAndPinionCs = 40,
    Reference = 41,
    Invalid = 42,
};

struct ObjectLink {
    ~ObjectLink() {}
    act::Actor* getObjectActor() const;
    bool getObjectProcWithAccessor(act::BaseProcAccessor& accessor) const;
    const char* getDescription() const;
    static const char* getDescriptionForType(MapLinkDefType t);
    static MapLinkDefType getTypeForName(const sead::SafeString& name);
    /// Returns whether a link of this type can carry a link signal.
    static bool isSignalType(MapLinkDefType t);
    static bool isPlacementLODOrForSaleLink(MapLinkDefType t);

    Object* other_obj = nullptr;
    MapLinkDefType type = MapLinkDefType::Invalid;
    MubinIter iter{};
};
KSYS_CHECK_SIZE_NX150(ObjectLink, 0x20);

struct ObjectLinkArray {
    bool checkLink(MapLinkDefType t, bool use_link_tag_flag);

    ObjectLink* findLinkWithType(MapLinkDefType type);
    ObjectLink* findLinkWithType_0(MapLinkDefType type);

    sead::Buffer<ObjectLink> links;
};
KSYS_CHECK_SIZE_NX150(ObjectLinkArray, 0x10);

class ObjectLinkData {
public:
    ObjectLinkData();

    void deleteArrays();
    void release(Object* obj, bool clear_reverse_links);
    bool allocLinksToSelf(s32 num_links, sead::Heap* heap);
    bool allocLinks(s32 num_demo_member, s32 num_other, s32 num_cs, sead::Heap* heap);
    bool allocRails(s32 num_rails, sead::Heap* heap);
    bool addLink(Object* other, const sead::SafeString& type, bool map_passive, Object* src,
                 MubinIter* iter);
    bool isGroupInitComplete() const;

    bool isGenGroupInitState3() const;
    void setNumExecLinkTagTo1();
    void requestGenGroupInit();

    /// Adds the link from @a src to this object's list of incoming links.
    bool addLinkToSelf(Object* src, ObjectLink* link, Object* target);
    /// Asks the generation group to spawn @a obj.
    void spawnGenGroupActor(Object* obj);
    bool checkCreateLinkObjRevival() const;
    bool checkDeleteLinkObjRevival() const;
    /// Returns whether the generation group is ready for a new actor to be spawned.
    bool isGenGroupReadyToSpawn() const;

    ObjectLink* findLinkWithType(MapLinkDefType t);
    ObjectLink* findLinkWithType_0(MapLinkDefType t);

    /// Finds the object in this link data whose unit config name matches `name`.
    Object* findObjectByName(const sead::SafeString& name);

    /// Refreshes the generation group's last update frame and load distance for @a pos.
    bool updateGenGroup(const sead::Vector3f* pos);

    void setGenGroup(GenGroup* group);

    void setupLinks(PlacementActors* pa, Object* obj, sead::Heap* heap, bool map_passive);

    bool checkCreateOrDeleteLinkObjRevival() const {
        return checkDeleteLinkObjRevival() || checkCreateLinkObjRevival();
    }

    /// Returns whether the radar search should skip the objects in this object's generation group.
    bool shouldSkipRadar() const;

    Object* mCreateLinksSrcObj = nullptr;
    Object* mDeleteLinksSrcObj = nullptr;

    sead::Buffer<Object*> mObjects;
    ObjectLinkArray mLinksOther{};
    ObjectLinkArray mLinksCs{};
    ObjectLinkArray mLinksToSelf{};

    // Never read by the game; only zero-initialised by the constructor.
    u32 _50 = 0;
    bool mWaitFrameStarted = false;
    bool mAppearFade = false;
    bool mNoAutoDemoMember = false;
    bool mSpawnRequested = false;

    GenGroup* mGenGroup = nullptr;
    Rail* mRails = nullptr;
};
KSYS_CHECK_SIZE_NX150(ObjectLinkData, 0x68);

}  // namespace ksys::map
