#pragma once

#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>

#include "KingSystem/Map/mapTypes.h"
#include "KingSystem/System/StagePreActorCache.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gdt {
class Manager;
}

namespace ksys::map {

class LazyTraverseList;
class MubinIter;
class Object;

class PlacementAreaMgr {
    // Six face vectors of a box: the + and - of each x, y, z as a vector
    class FaceVectors {
    public:
        FaceVectors() = default;
        explicit FaceVectors(const sead::Vector3f& v) : FaceVectors(v, v) {}

        // parameter names only based on default values
        FaceVectors(const sead::Vector3f& plus, const sead::Vector3f& minus) {
            data[0] = {0.0f - minus.x, 0.0f, 0.0f};
            data[1] = {0.0f + plus.x, 0.0f, 0.0f};
            data[2] = {0.0f, 0.0f, 0.0f - minus.z};
            data[3] = {0.0f, 0.0f, 0.0f + plus.z};
            data[4] = {0.0f, 0.0f - minus.y, 0.0f};
            data[5] = {0.0f, 0.0f + plus.y, 0.0f};
        }

        // needs an assert
        sead::Vector3f& operator[](size_t idx) { return data[idx]; }

        const sead::Vector3f& operator[](size_t idx) const { return data[idx]; }

    private:
        sead::Vector3f data[6]{};
    };

    // Box faces and related data of a hide area ("AreaCulling_InnerHide" or
    // "AreaCulling_TwinsHide").
    struct HideArea {
        // Value of the "CullingOption" parameter; names give the culling type it selects.
        enum class CullingOption : s32 {
            None = 0,
            Culling_1 = 1,
            Culling_3 = 2,
            Culling_F = 3,
            Culling_1F = 4,
            Culling_33 = 5,
            Culling_3B = 6,
            Culling_1B = 7,
            Culling_18 = 8,
            Culling_10 = 9,
            Culling_13 = 10,
            Culling_43 = 11,
            Culling_9B = 12,
        };

        enum class CullingType : u8 {
            None,
            Culling_1 = 1 << 0,
            Culling_2 = 1 << 1,
            Culling_4 = 1 << 2,
            Culling_8 = 1 << 3,
            Culling_10 = 1 << 4,
            Culling_20 = 1 << 5,
            Culling_40 = 1 << 6,
            Culling_80 = 1 << 7,

            Culling_3 = Culling_2 | Culling_1,
            Culling_B = Culling_8 | Culling_3,
            Culling_F = Culling_8 | Culling_4 | Culling_3,
            Culling_13 = Culling_10 | Culling_3,
            Culling_18 = Culling_10 | Culling_8,
            Culling_1B = Culling_10 | Culling_B,
            Culling_1F = Culling_10 | Culling_F,
            Culling_30 = Culling_20 | Culling_10,
            Culling_33 = Culling_30 | Culling_3,
            Culling_3B = Culling_30 | Culling_B,
            Culling_43 = Culling_40 | Culling_3,
            Culling_9B = Culling_80 | Culling_1B,
        };

        FaceVectors base{}, calc{}, load{}, normals{};
        sead::Vector3f translate{};
        s8 npc_idx;  // index into mNpc of the NPC area this hide area is attached to
        u8 hide_room_num;
        u8 num_linked_areas;
        sead::SafeArray<int, 6> linked_areas{};  // indices into mInnerHide of linked areas
        // Culling state refreshed every frame by the area manager: which of the nested
        // inner hide boxes (translate check, load, calc, base) the player currently is in.
        struct Params {  // _148 : u16
            bool hide_out_side : 1;
            bool is_connect_neighbor_area : 1;
            bool inside_trans : 1;
            bool inside_load : 1;
            bool inside_calc : 1;
            bool inside_base : 1;
            CullingType culling : 8;
        } params{};
        KSYS_CHECK_SIZE_NX150(Params, 0x2);

        // helpers
        HideArea() { memset(&params, 0, sizeof(params)); }

        void addLink(const int& idx);  // unsure about name
    };
    KSYS_CHECK_SIZE_NX150(HideArea, 0x14C);

    struct OuterNPCMementary {
        sead::Vector3f translate;
        f32 scale;

        // should probably remove
        bool isInside(const sead::Vector3f& pos) const {
            return (pos - translate).squaredLength() < sead::Mathf::square(scale);
        }
    };
    KSYS_CHECK_SIZE_NX150(OuterNPCMementary, 0x10);

    struct GeneralArea {  // InnerOn?
        enum class Type : u8 { None = 0, LoadOpt = 2 };

        sead::BoundBox3f bb{};
        u32 id;
        Type type;
        bool loaded;
    };
    KSYS_CHECK_SIZE_NX150(GeneralArea, 0x20);

    struct JudgeArea {
        sead::BoundBox3f bb{};
        sead::SafeArray<GeneralArea*, 8> parent_areas{};
        sead::SafeArray<u32, 8> parent_ids{};
        s32 parent_count = 0;
    };
    KSYS_CHECK_SIZE_NX150(JudgeArea, 0x80);

    struct OptArea {
        GeneralArea* parent_area;
        sead::FixedSafeString<16> id{};
    };
    KSYS_CHECK_SIZE_NX150(OptArea, 0x30);

    struct FarModel {
        sead::Vector3f translate;
        sead::Vector3f rotate;
        sead::Vector3f scale;
        sead::FixedSafeString<16> id{};
    };
    KSYS_CHECK_SIZE_NX150(FarModel, 0x50);

public:
    enum class Flag : u16 {
        Remains = 1 << 0,
        AocField = 1 << 1,
        FireOrWindRemains = 1 << 2,
        InsideNpcArea = 1 << 3,
        SkipBoundsCheck = 1 << 4,
        WindRelicFlag = 1 << 5,
        FirstInCastleBossRoom = 1 << 6,
        LastBoss = 1 << 7,
        // Union of the culling options (HideArea::CullingType) of the inner hide areas the
        // player is currently inside.
        Culling_1 = 1 << 8,
        Culling_2 = 1 << 9,
        Culling_4 = 1 << 10,
        Culling_8 = 1 << 11,
        Culling_10 = 1 << 12,
        Culling_20 = 1 << 13,
        SkipInnerHideCheck = 1 << 14,
        FinalTrial = 1 << 15
    };

    // d1f4d8
    static bool getIsPlayedDemo145AndFirstInCastleBossRoom(ksys::gdt::Manager& gdm,
                                                           bool* first_in_ganon_boss_room,
                                                           bool* played_demo_145);

    // d1c8c0
    PlacementAreaMgr();
    ~PlacementAreaMgr();

    // d1cecc
    bool parseAreas(const sead::SafeString& unit_config_name, const MubinIter& obj_iter);
    // d1e578
    void x();
    void addLinkPair(const int& idx, const int& sub_idx);
    // d1eb24
    void postPlaceActorsUpdateFlagsAndLazyTraverse();
    bool insideInnerHideTrans(const int& idx);
    bool insideInnerHideBase(const int& idx);
    bool insideInnerHideCalc(const int& idx);
    bool insideInnerHideLoad(const int& idx);
    void loadDemoCulling(const sead::SafeString& demo_name);
    void unloadDemoCulling();
    // d1fe78
    bool shouldSkipSpawnOneHitChallengeActor(const Object& obj);
    // d20bcc
    bool shouldSkipSpawn(const Object& obj, bool a3);
    bool insideInnerHideBase(const sead::Vector3f& pos, const float& dist_from_face,
                             const int& idx);
    bool isPlayerInsideNpc(const sead::Vector3f& pos);
    // d21ddc
    bool boundsChecking(sead::Vector3f* pos, const f32* scale, Object* obj, bool x);
    bool insideInnerHideCalc(const sead::Vector3f& pos, const float& dist_from_face,
                             const int& idx);
    bool insideAlphaBase(const sead::Vector3f& pos, const float& dist_from_face);
    bool insideOmegaBase();
    bool insideOmegaBase(const sead::Vector3f& pos, const float& dist_from_face);
    bool insideAlphaBase();
    // d231cc
    void boundsChecking_1();  // looks eerily similar to boundsChecking
    // d2388c
    void weirdSetup(const sead::Vector3f& pos);  // perhaps used with teleport feature?
    bool isInsideNpc(const sead::Vector3f& pos);
    // d24400
    void pushFarModels();
    // d2449c
    bool isInnerHideConnected(const int& idx, const int& sub_idx);

    s8 isInsideNpcIdx(const sead::Vector3f& pos);
    GeneralArea* findGeneralArea(const u32& id);

    sead::TypedBitFlag<Flag> mFlags;
    bool mIsOneHitChallengeActive = false;
    bool mNotAocField = false;
    bool mInsideCulling80Area = false;
    sead::SafeArray<HideArea, 512> mInnerHide{};  // parseObj
    s32 mInnerHideCount;
    HideArea mAlpha{}, mOmega{};  // parseObj
    sead::SafeArray<OuterNPCMementary, 26> mNpc{};
    sead::Vector3f mPlayerPos;
    f32 mCameraAngleMaybe = 50.0f;  // fov?
    s32 mActiveNpc;                 // 0 - 25
    LazyTraverseList* mObjects = StagePreActorCache::instance()->getObjects();
    sead::SafeArray<JudgeArea, 16> mJudgeArea{};
    s32 mJudgeAreaCount;
    sead::SafeArray<char, 128> mUnusedAreaBuffer{};  // probably not char, not read anywhere
    s32 mUnusedAreaCount;
    sead::SafeArray<GeneralArea, 64> mGeneralAreas{};
    s32 mGeneralAreasCount;
    sead::SafeArray<OptArea, 4> mOptAreas{};
    s32 mOptAreasCount;
    OptArea* mIntroArea;
    sead::SafeArray<FarModel, 128> mFarModels{};
    s32 mFarModelsCount;
    f32 mMinDispDistance;    // objects with a lower display distance are skipped
    u8 mActiveNpcFlags = 0;  // flags derived from mActiveNpc
};
KSYS_CHECK_SIZE_NX150(PlacementAreaMgr, 0x2D5D0);

}  // namespace ksys::map