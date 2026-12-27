#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class Model;
class ModelInfo;
class ModelUnit;

/// A set of model units of a model, of which one at a time is the current one.
class ModelUnitGroup : public sead::hostio::Node {
public:
    /// The names of the model units that belong to the group.
    struct CreateArg {
        CreateArg(const sead::SafeString& name, const sead::SafeString& name2);

        sead::SafeArray<sead::SafeString, 0x100> mNames;
        s32 mCount;  // 0x1000
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x1008);

    ModelUnitGroup(const CreateArg& arg, Model* model, sead::Heap* heap, sead::Heap* debug_heap);
    virtual ~ModelUnitGroup();

    /// Makes the model unit at @a index of the group the current one and returns it.
    ModelUnit* setCurrent(int index);

private:
    friend class Model;

    Model* mModel;                     // 0x08
    sead::PtrArray<ModelInfo> mUnits;  // 0x10
    /// The model unit that is currently selected by the group.
    ModelInfo* mCurrent;  // 0x20
    /// Links the groups of a model together.
    ModelUnitGroup* mNext;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelUnitGroup, 0x30);

}  // namespace gsys
