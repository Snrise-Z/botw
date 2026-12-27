#pragma once

#include <container/seadObjList.h>
#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace aal {
class Listener;
}

namespace gsys {
class G3dResModelEx;
}

namespace ksys::map {
class PlacementMgr;
}

namespace ksys::snd {

/// Borrowed from the grass sound controller. The trailing fields are not modeled;
/// the controller owns the grid and its lifetime.
class PlantSoundPointGrid {
    PlantSoundPointGrid();
    virtual ~PlantSoundPointGrid();
    PlantSoundPointGrid(const PlantSoundPointGrid&) = delete;
    PlantSoundPointGrid& operator=(const PlantSoundPointGrid&) = delete;

public:
    void init(sead::Heap* heap);
    void finalize();
    void reset();

private:
    enum PlantType { Bush, Grass, NumPlantTypes };
    enum class UpdatePhase : s32 { CollectPoints, UpdateNearestPoints };
    static constexpr s32 NumCells = 9;
    static constexpr s32 NumSectors = 32;

    struct PointGroup {
        void init(s32 capacity, sead::Heap* heap);

        sead::SafeArray<sead::ObjList<sead::Vector3f>, NumCells> mCells;
        gsys::G3dResModelEx* mModels[20];
        s32 mNumModels;
    };
    KSYS_CHECK_SIZE_NX150(PointGroup, 0x258);

    struct NearestPoints {
        NearestPoints();

        struct Point {
            sead::Vector3f mPosition = sead::Vector3f::zero;
            f32 mDistance = sead::Mathf::maxNumber();
        };
        Point mSectors[NumPlantTypes][NumSectors];
    };
    KSYS_CHECK_SIZE_NX150(NearestPoints, 0x400);

    void resetCellIndices();
    void collectPoints(map::PlacementMgr* placement, const aal::Listener* listener);
    /// 0x71012c0898: callback for one clustered instance in the current sample cell.
    bool collectPlantPoint(void* instance);
    void updateNearestPoints(const aal::Listener* listener);

    PointGroup mGroups[NumPlantTypes];
    NearestPoints mNearestPoints;
    // Logical cells in the moving 3x3 grid map to reusable point lists.
    s32 mCellIndices[NumCells];
    s32 mGridX;
    s32 mGridZ;
    s32 mNextSampleIndex;
    s32 mActiveCell;
    gsys::G3dResModelEx* mNonPlantModels[40];
    s32 mNumNonPlantModels;
    UpdatePhase mPhase;
};

}  // namespace ksys::snd
