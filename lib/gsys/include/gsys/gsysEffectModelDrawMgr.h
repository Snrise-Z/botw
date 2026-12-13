#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>

#include <gsys/gsysEffectModelDrawUnit.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
namespace lght {
class LocalLightMapObj;
}
}  // namespace agl

namespace gsys {

class ModelDrawObj;

/// Manages the effect models of a model scene.
class EffectModelDrawMgr {
public:
    EffectModelDrawMgr();
    ~EffectModelDrawMgr();

    bool initialize(int numUnits, int numDrawObjs, u32 numViews, sead::Heap* heap);

    /// Registers a new effect model. Returns its id, or -1 if it could not be registered.
    u32 addModel(EffectModelDrawUnit::CreateArg arg, sead::Heap* heap);

    /// Marks the model with the given id for deletion.
    bool requestDeleteModel(u32 id);

    /// Deletes the model with the given id. Returns whether it was deleted.
    bool execDeleteModel(u32 id);

    void preCalc();
    void postCalc();

    bool addInstance(u32 id, u32 view, const sead::Matrix34f& matrix,
                     const sead::Vector3f& position, const agl::lght::LocalLightMapObj* light,
                     u16 instance_value);

    sead::Buffer<EffectModelDrawUnit>& getUnits() { return mUnits; }

private:
    friend class EffectModelDrawUnit;

    u32 mNumUnits;                             // 0x00
    s32 mNumDrawObjs;                          // 0x04
    u16 mFlags;                                // 0x08
    u8 _0a[0x10 - 0x0a];                       // 0x0a
    sead::Buffer<EffectModelDrawUnit> mUnits;  // 0x10
    ModelDrawObj* mDrawObjs;                   // 0x20
    sead::CriticalSection mDrawObjsMutex;      // 0x28
    sead::CriticalSection mMutex;              // 0x68
};
KSYS_CHECK_SIZE_NX150(EffectModelDrawMgr, 0xa8);

}  // namespace gsys
