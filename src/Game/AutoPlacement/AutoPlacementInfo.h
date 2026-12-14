#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace uking {

/// Base class that provides the Byaml parsing hook used by AutoPlacementInfo.
class AutoPlacementInfoBase {
public:
    virtual ~AutoPlacementInfoBase() = default;
    virtual bool parseByaml(const al::ByamlIter& iter, sead::Heap* heap) { return true; }
};

/// Describes the areas that may be used for auto placement.
class AutoPlacementInfo : public AutoPlacementInfoBase {
public:
    /// An entry of a map static mubin that describes a rectangular or circular area.
    struct Area {
        f32 mPosX;       // 0x00
        f32 mPosZ;       // 0x04
        f32 mScaleX;     // 0x08
        f32 mScaleZ;     // 0x0c
        f32 mRotateY;    // 0x10
        u16 mShape;      // 0x14
        u16 mFlags = 0;  // 0x16
    };
    KSYS_CHECK_SIZE_NX150(Area, 0x18);

    /// An area returned by collectAreasNearPos.
    struct AreaInRange {
        sead::Vector3f mPos;    // 0x00
        sead::Vector3f mRot;    // 0x0c
        sead::Vector3f mScale;  // 0x18
        u16 mShape;             // 0x24
        u16 mFlags;             // 0x26
    };
    KSYS_CHECK_SIZE_NX150(AreaInRange, 0x28);

    struct AreaInRangeList {
        sead::SafeArray<AreaInRange, 32> mAreas;  // 0x000
        s32 mNumAreas = 0;                        // 0x500
    };
    KSYS_CHECK_SIZE_NX150(AreaInRangeList, 0x504);

    AutoPlacementInfo(const char* name, s32 num_area_names, const char* const* area_names);
    ~AutoPlacementInfo() override;

    bool parseByaml(const al::ByamlIter& iter, sead::Heap* heap) override;

    bool init(sead::Heap* heap, bool load_height);
    bool loadMapStatic(sead::Heap* heap);
    bool parseMapStaticByaml(sead::Heap* heap);

    /// Collects the areas close to @a pos into @a out.
    bool collectAreasNearPos(const sead::Vector3f& pos, bool check_one_hit, u16 area_type,
                             AreaInRangeList* out, f32 radius);

    /// Returns whether @a pos is inside one of the areas.
    bool isPosInAnyArea(const sead::Vector3f& pos, bool check_one_hit, u16 area_type,
                        sead::IDelegate1R<const Area*, f32>* delegate);

private:
    /// The areas that were parsed into one cell of the 10x8 map grid.
    struct Cell {
        s32 mNumAreas = 0;       // 0x00
        Area* mAreas = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Cell, 0x10);

    /// Returns the height of @a area, or 0 if the heights were not loaded.
    f32 getAreaHeight(const Area* area) const;

    /// Collects the areas of one grid cell that are close to @a pos.
    s32 findAreaInCell(s32 cell_x, s32 cell_y, const sead::Vector3f& pos, bool check_one_hit,
                       u16 area_type, AreaInRangeList* out,
                       sead::IDelegate1R<const Area*, f32>* delegate, f32 radius);

    /* 0x008 */ sead::FixedSafeString<32> mMapName;
    /* 0x040 */ sead::SafeString mName;
    /* 0x050 */ ksys::res::Handle* mHandle = nullptr;
    /* 0x058 */ sead::Buffer<Area> mAreas;
    /* 0x068 */ sead::SafeArray<sead::SafeArray<Cell, 8>, 10> mCells;
    /* 0x568 */ s32 mNumAreaNames = 0;
    /* 0x570 */ const char* const* mAreaNames = nullptr;
    /* 0x578 */ sead::Buffer<f32> mAreaHeights;
    /* 0x588 */ bool mHasHeight = false;
};
KSYS_CHECK_SIZE_NX150(AutoPlacementInfo, 0x590);

/// The names of the areas that forbid auto placement, in the order used by AutoPlacementInfo.
extern const char* const* sNonAutoPlacementAreaNames;

}  // namespace uking
