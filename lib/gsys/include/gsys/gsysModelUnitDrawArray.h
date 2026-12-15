#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelUnit;
class ModelRenderUnitNW;

// TODO
class ModelUnitDrawArray : public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumDrawUnits;          // 0x0
        bool mCreateDrawObjs;       // 0x4
        bool mCreateLocalLightMap;  // 0x5
    };

    ModelUnitDrawArray();
    virtual ~ModelUnitDrawArray();

    void setSize(int size);
    int getSize() const { return mSize; }

private:
    friend class EffectModelDrawUnit;
    friend class ModelUnit;
    friend class ModelNW;

    void initialize_(ModelUnit* unit, const CreateArg& arg, sead::Heap* heap,
                     sead::Heap* debug_heap);

    ModelRenderUnitNW* createModelRenderUnitNW_(int shape_index, sead::Heap* heap);
    bool createLocalLightMapObj(sead::Heap* heap);

    u8 _08[0x8];  // 0x08

public:
    /// The buffer of per-instance draw units that is currently bound.
    void* mDrawData;  // 0x10
    /// The number of draw units in the buffer.
    s32 mNumDrawUnits;  // 0x18

private:
    s32 mSize;            // 0x1c
    u8 _20[0x88 - 0x20];  // 0x20
};
KSYS_CHECK_SIZE_NX150(ModelUnitDrawArray, 0x88);

}  // namespace gsys
