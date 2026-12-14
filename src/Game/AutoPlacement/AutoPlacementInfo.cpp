#include "Game/AutoPlacement/AutoPlacementInfo.h"

#include <basis/seadNew.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>

#include "Game/AutoPlacement/MapStaticLoadMgr.h"
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking {

// NON_MATCHING: the member initialisation stores are scheduled differently and the compiler's bulk
// zeroing of the cell array starts eight bytes earlier than in the original; the constructed object
// is identical.
AutoPlacementInfo::AutoPlacementInfo(const char* name, s32 num_area_names,
                                     const char* const* area_names)
    : mName(name), mCells{} {
    if (num_area_names >= 1 && area_names) {
        mNumAreaNames = num_area_names < 16 ? num_area_names : 16;
        mAreaNames = area_names;
    }
}

AutoPlacementInfo::~AutoPlacementInfo() {
    mAreas.freeBuffer();
    mAreaHeights.freeBuffer();
}

bool AutoPlacementInfo::init(sead::Heap* heap, bool load_height) {
    mHasHeight = load_height;
    return loadMapStatic(heap);
}

[[gnu::noinline]] bool AutoPlacementInfo::loadMapStatic(sead::Heap* heap) {
    mMapName.copy(ksys::StageInfo::getCurrentMapType());
    return parseMapStaticByaml(heap);
}

bool AutoPlacementInfo::parseMapStaticByaml(sead::Heap* heap) {
    mHandle = MapStaticLoadMgr::getMapStaticMubin(mMapName);
    if (!mHandle)
        return false;
    if (!mHandle->requestedLoad() || !mHandle->isSuccess())
        return false;
    if (!mHandle)
        return false;
    if (!mHandle->requestedLoad() || !mHandle->isSuccess())
        return false;

    auto* resource = sead::DynamicCast<sead::DirectResource>(mHandle->getResource());
    if (!resource)
        return false;

    al::ByamlIter iter(resource->getRawData());
    if (!iter.isValid())
        return false;

    return parseByaml(iter, heap);
}

f32 AutoPlacementInfo::getAreaHeight(const Area* area) const {
    if (!mHasHeight)
        return 0.0f;

    return mAreaHeights[area - mAreas.getBufferPtr()];
}

// NON_MATCHING: the compiler shares the block that appends a gathered area between the box and
// circle cases instead of duplicating it as the original does, and it strength-reduces the height
// lookup index and the bounds comparison chain differently; the values and control flow are the
// same.
s32 AutoPlacementInfo::findAreaInCell(s32 cell_x, s32 cell_y, const sead::Vector3f& pos,
                                      bool check_one_hit, u16 area_type, AreaInRangeList* out,
                                      sead::IDelegate1R<const Area*, f32>* delegate, f32 radius) {
    if (static_cast<u32>(cell_x) > 9 || static_cast<u32>(cell_y) > 7)
        return -1;

    const Cell& cell = mCells[cell_x][cell_y];
    const Area* area = cell.mAreas;
    const s32 num = cell.mNumAreas;

    for (s32 i = 0; i != num; ++i, ++area) {
        if (check_one_hit && (area->mFlags & area_type) == 0)
            continue;

        f32 size_offset = 0.0f;
        if (delegate)
            size_offset = delegate->invoke(area);

        const f32 dx = pos.x - area->mPosX;
        const f32 dz = pos.z - area->mPosZ;
        const f32 size_x = (size_offset + area->mScaleX) * radius;

        if (area->mShape == 1) {
            const f32 cos = sead::Mathf::cos(area->mRotateY);
            const f32 sin = sead::Mathf::sin(area->mRotateY);
            const f32 x = dx * cos - dz * sin;
            const f32 z = dz * cos + dx * sin;
            const f32 size_z = (size_offset + area->mScaleZ) * radius;
            if (!(z < size_z && x > -size_x && x < size_x && z > -size_z))
                continue;
        } else {
            if (dx * dx + dz * dz >= size_x * size_x)
                continue;
        }

        if (!out)
            return i;

        if (out->mNumAreas >= 32)
            return i;

        AreaInRange& entry = out->mAreas[out->mNumAreas];
        entry.mPos.x = area->mPosX;
        entry.mPos.y = getAreaHeight(area);
        entry.mPos.z = area->mPosZ;
        entry.mRot.x = 0.0f;
        entry.mRot.y = area->mRotateY;
        entry.mRot.z = 0.0f;
        entry.mScale.x = area->mScaleX;
        entry.mScale.y = 1.0f;
        entry.mScale.z = area->mScaleZ;
        entry.mShape = area->mShape;
        entry.mFlags = area->mFlags;
        ++out->mNumAreas;
    }

    return -1;
}

bool AutoPlacementInfo::collectAreasNearPos(const sead::Vector3f& pos, bool check_one_hit,
                                            u16 area_type, AreaInRangeList* out, f32 radius) {
    out->mNumAreas = 0;

    const s32 cell_x = sead::Mathi::clamp((static_cast<s32>(pos.x) + 5000) / 1000, 0, 9);
    const s32 cell_y = sead::Mathi::clamp((static_cast<s32>(pos.z) + 4000) / 1000, 0, 7);

    findAreaInCell(cell_x, cell_y, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x - 1, cell_y - 1, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x, cell_y - 1, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x + 1, cell_y - 1, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x - 1, cell_y, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x + 1, cell_y, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x - 1, cell_y + 1, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x, cell_y + 1, pos, check_one_hit, area_type, out, nullptr, radius);
    findAreaInCell(cell_x + 1, cell_y + 1, pos, check_one_hit, area_type, out, nullptr, radius);

    return out->mNumAreas > 0;
}

bool AutoPlacementInfo::isPosInAnyArea(const sead::Vector3f& pos, bool check_one_hit, u16 area_type,
                                       sead::IDelegate1R<const Area*, f32>* delegate) {
    const s32 cell_x = sead::Mathi::clamp((static_cast<s32>(pos.x) + 5000) / 1000, 0, 9);
    const s32 cell_y = sead::Mathi::clamp((static_cast<s32>(pos.z) + 4000) / 1000, 0, 7);

    if (findAreaInCell(cell_x, cell_y, pos, check_one_hit, area_type, nullptr, delegate, 1.0f) !=
        -1)
        return true;
    if (findAreaInCell(cell_x - 1, cell_y - 1, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x, cell_y - 1, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x + 1, cell_y - 1, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x - 1, cell_y, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x + 1, cell_y, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x - 1, cell_y + 1, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    if (findAreaInCell(cell_x, cell_y + 1, pos, check_one_hit, area_type, nullptr, delegate,
                       1.0f) != -1)
        return true;
    return findAreaInCell(cell_x + 1, cell_y + 1, pos, check_one_hit, area_type, nullptr, delegate,
                          1.0f) != -1;
}

// NON_MATCHING: register allocation and instruction scheduling differ throughout the large body,
// and the string comparison is expanded in a different order; the parsed data is identical.
bool AutoPlacementInfo::parseByaml(const al::ByamlIter& iter, sead::Heap* heap) {
    al::ByamlIter area_list_iter;
    if (!iter.tryGetIterByKey(&area_list_iter, mName.cstr()))
        return true;

    const s32 num = area_list_iter.getSize();
    if (num < 1)
        return true;

    if (!mAreas.tryAllocBuffer(num, heap, 8))
        return false;

    if (mHasHeight) {
        if (!mAreaHeights.tryAllocBuffer(num, heap, 8))
            return false;
    }

    s32 count = 0;
    s32 group_start = 0;
    s32 group_count = 0;
    s32 prev_cell_x = -1;
    s32 prev_cell_y = -1;

    for (s32 i = 0; i < num; ++i) {
        al::ByamlIter area_iter;
        if (!area_list_iter.tryGetIterByIndex(&area_iter, i))
            continue;

        sead::Vector3f translate;
        if (!al::tryGetByamlV3f(&translate, area_iter, "Translate"))
            continue;

        Area& area = mAreas[count];
        area.mPosX = translate.x;
        area.mPosZ = translate.z;
        if (mHasHeight)
            mAreaHeights[count] = translate.y;

        const s32 cell_x = sead::Mathi::clamp((static_cast<s32>(translate.x) + 5000) / 1000, 0, 9);
        const s32 cell_y = sead::Mathi::clamp((static_cast<s32>(translate.z) + 4000) / 1000, 0, 7);

        if (prev_cell_x != cell_x || prev_cell_y != cell_y) {
            if (prev_cell_x != -1) {
                Cell& cell = mCells[prev_cell_x][prev_cell_y];
                if (cell.mAreas) {
                    sead::FixedSafeString<256> msg;
                    msg.format("(%f, ?, %f)→(%f, %f, %f)", mAreas[count - 1].mPosX,
                               mAreas[count - 1].mPosZ, translate.x, translate.y, translate.z);
                }
                if (group_count > 0) {
                    cell.mNumAreas = group_count;
                    cell.mAreas = &mAreas[group_start];
                }
            }
            group_count = 0;
            group_start = count;
            prev_cell_x = cell_x;
            prev_cell_y = cell_y;
        }

        f32 rotate_y = 0.0f;
        if (area_iter.tryGetFloatByKey(&rotate_y, "RotateY"))
            area.mRotateY = sead::Mathf::deg2rad(rotate_y);
        else
            area.mRotateY = 0.0f;

        sead::Vector3f scale;
        if (al::tryGetByamlV3f(&scale, area_iter, "Scale")) {
            area.mScaleX = scale.x;
            area.mScaleZ = scale.z;
        } else {
            area.mScaleX = 1.0f;
            area.mScaleZ = 1.0f;
        }

        area.mShape = 0;
        const char* shape = nullptr;
        if (area_iter.tryGetStringByKey(&shape, "Shape")) {
            if (sead::SafeString(shape) == "Box")
                area.mShape = 1;
        } else {
            if (area.mScaleX - area.mScaleZ > 0.01f || area.mScaleX - area.mScaleZ < -0.01f) {
                sead::FixedSafeString<128> msg;
                ksys::map::placement::getMubinPath(msg, translate);
            }
        }

        area.mFlags = 0;
        for (s32 n = 0; n < mNumAreaNames; ++n) {
            bool value;
            if (area_iter.tryGetBoolByKey(&value, mAreaNames[n])) {
                const u16 mask = 1 << n;
                if (value)
                    area.mFlags |= mask;
                else
                    area.mFlags &= ~mask;
            }
        }

        ++count;
        ++group_count;
    }

    if (group_count > 0) {
        Cell& cell = mCells[prev_cell_x][prev_cell_y];
        cell.mNumAreas = group_count;
        cell.mAreas = &mAreas[group_start];
    }

    return true;
}

namespace {

const char* const sNonAutoPlacementAreaNamesData[] = {
    "NonAutoPlacementEnemy", "NonAutoPlacementAnimal", "NonAutoPlacementInsect",
    "NonAutoPlacementFish",  "NonAutoPlacementBird",   "NonAutoPlacementMaterial",
    "NonEnemySearchPlayer",
};

}  // namespace

const char* const* sNonAutoPlacementAreaNames = sNonAutoPlacementAreaNamesData;

}  // namespace uking
