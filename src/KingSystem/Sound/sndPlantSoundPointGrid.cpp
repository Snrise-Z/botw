#include "KingSystem/Sound/sndPlantSoundPointGrid.h"

#include <algorithm>
#include <prim/seadDelegate.h>
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "aal/Listener.h"

namespace ksys::snd {

PlantSoundPointGrid::NearestPoints::NearestPoints() = default;

// NON_MATCHING: Clang combines the scaling and sign extension of the 32-bit buffer size,
// and tests the capacity before computing the last free-list index.
void PlantSoundPointGrid::PointGroup::init(s32 capacity, sead::Heap* heap) {
    if (capacity > 0) {
        const s32 buffer_size =
            s32(sead::ObjList<sead::Vector3f>::calculateWorkBufferSize(capacity));
        for (s32 i = 0; i < mCells.size(); ++i) {
            if (auto* buffer = sead::AllocBuffer(buffer_size, heap, sizeof(void*)))
                mCells[i].setBuffer(capacity, buffer);
        }
    }
    mNumModels = 0;
}

inline void PlantSoundPointGrid::resetCellIndices() {
    for (s32 i = 0; i < NumCells; ++i)
        mCellIndices[i] = i;
}

void PlantSoundPointGrid::init(sead::Heap* heap) {
    constexpr s32 capacities[NumPlantTypes] = {20, 40};
    for (s32 i = 0; i < NumPlantTypes; ++i)
        mGroups[i].init(capacities[i], heap);
    resetCellIndices();
}

void PlantSoundPointGrid::finalize() {
    for (auto& group : mGroups) {
        for (s32 i = 0; i < group.mCells.size(); ++i)
            group.mCells[i].freeBuffer();
    }
}

void PlantSoundPointGrid::reset() {
    for (auto& group : mGroups) {
        for (s32 i = 0; i < group.mCells.size(); ++i)
            group.mCells[i].clear();
        group.mNumModels = 0;
    }
    resetCellIndices();
    mPhase = UpdatePhase::CollectPoints;
}

// NON_MATCHING: bounds checks on the shifted cells use wider indices. The compiler also
// counts down the traversal array's byte length and copies the translation one float at a time.
void PlantSoundPointGrid::collectPoints(map::PlacementMgr* placement,
                                        const aal::Listener* listener) {
    sead::Vector3f position;
    listener->mMatrix.getTranslation(position);
    sead::Vector2i grid;
    placement->getClusterCell(&grid, position);

    if (grid.x != mGridX || grid.y != mGridZ) {
        // The first update starts at INT_MIN. Wrap the deltas before adding cell offsets.
        const s64 dx = s32(u32(grid.x) - u32(mGridX));
        const s64 dz = s32(u32(grid.y) - u32(mGridZ));
        s32 indices[NumCells];
        bool available[NumCells];
        std::fill_n(indices, NumCells, -1);
        std::fill_n(available, NumCells, true);

        for (s32 z = 0; z < 3; ++z) {
            const s64 old_z = z + dz;
            if (old_z < 0 || old_z >= 3)
                continue;
            for (s32 x = 0; x < 3; ++x) {
                const s64 old_x = x + dx;
                if (old_x < 0 || old_x >= 3)
                    continue;
                const s32 cell = mCellIndices[old_z * 3 + old_x];
                available[cell] = false;
                indices[z * 3 + x] = cell;
            }
        }

        // Keep overlapping cells, then recycle free lists in ascending slot order.
        for (s32 j = 0; j < NumCells; ++j) {
            if (indices[j] >= 0)
                continue;
            for (s32 i = 0; i < NumCells; ++i) {
                if (!available[i])
                    continue;
                for (auto& group : mGroups) {
                    group.mCells[i].clear();
                    group.mNumModels = 0;
                }
                available[i] = false;
                indices[j] = i;
                break;
            }
        }
        std::copy_n(indices, NumCells, mCellIndices);
    }
    mGridX = grid.x;
    mGridZ = grid.y;

    // Sample the center first, then one cell along the perimeter per update.
    static constexpr s32 offsets[NumCells][2] = {
        {0, 0}, {-1, -1}, {0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0},
    };
    const auto& offset = offsets[mNextSampleIndex];
    const s32 cell_index = 4 + offset[0] + 3 * offset[1];
    auto sample = position;
    auto delta = sead::Vector3f::zero;
    delta.x = offset[0] * 20.0f;
    delta.z = offset[1] * 20.0f;
    sample += delta;
    if (++mNextSampleIndex >= NumCells)
        mNextSampleIndex = 0;

    mActiveCell = mCellIndices[cell_index];
    for (auto& group : mGroups) {
        group.mCells[mActiveCell].clear();
        group.mNumModels = 0;
    }
    mNumNonPlantModels = 0;

    sead::Delegate1R<PlantSoundPointGrid, void*, bool> callback(
        this, &PlantSoundPointGrid::collectPlantPoint);
    placement->requestClusteredRendererDraw(sample, 0.0f, false, &callback);

    if (placement) {
        const auto& results = placement->mTraverseResults[1 - placement->mTraverseResultIdx];
        for (const auto& object : results.treeOrBushObjects) {
            if (auto* point = mGroups[Bush].mCells[mActiveCell].emplaceBack())
                *point = object.getTranslate();
        }
    }
}

void PlantSoundPointGrid::updateNearestPoints(const aal::Listener* listener) {
    for (s32 i = 0; i < NumPlantTypes; ++i) {
        auto& sectors = mNearestPoints.mSectors[i];
        for (auto& sector : sectors)
            sector.mDistance = sead::Mathf::maxNumber();

        for (s32 j = 0; j < NumCells; ++j) {
            const auto& cell = mGroups[i].mCells[j];
            for (const auto& position : cell) {
                sead::Vector3f local;
                listener->calcLocalPosition(&local, position);
                // The top five bits of the listener-relative angle select one of 32 sectors.
                const u32 index = local.x == 0.0f && local.z == 0.0f ?
                                      0 :
                                      sead::Mathf::atan2Idx(local.z, local.x) >> 27;
                const f32 distance = local.length();
                auto& nearest = sectors[index];
                if (distance < nearest.mDistance) {
                    nearest.mPosition = position;
                    nearest.mDistance = distance;
                }
            }
        }
    }
}

}  // namespace ksys::snd
