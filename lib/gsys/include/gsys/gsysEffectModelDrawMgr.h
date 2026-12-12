#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <thread/seadCriticalSection.h>

#include <gsys/gsysEffectModelDrawUnit.h>

namespace sead {
class Heap;
}

namespace gsys {

/// Manages the effect models of a model scene.
class EffectModelDrawMgr {
public:
    /// Registers a new effect model. Returns its id, or -1 if it could not be registered.
    u32 addModel(EffectModelDrawUnit::CreateArg arg, sead::Heap* heap);

    /// Marks the model with the given id for deletion.
    bool requestDeleteModel(u32 id);

    /// Deletes the model with the given id. Returns whether it was deleted.
    bool execDeleteModel(u32 id);

    sead::Buffer<EffectModelDrawUnit>& getUnits() { return mUnits; }

private:
    u32 mNumUnits;                             // 0x00
    u32 mNumDrawObjs;                          // 0x04
    u16 mFlags;                                // 0x08
    u8 _0a[0x10 - 0x0a];                       // 0x0a
    sead::Buffer<EffectModelDrawUnit> mUnits;  // 0x10
    u8 _20[0x68 - 0x20];                       // 0x20
    sead::CriticalSection mMutex;              // 0x68
};

}  // namespace gsys
