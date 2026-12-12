#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <thread/seadCriticalSection.h>

namespace sead {
class Heap;
}

namespace gsys {

class Model;
class ModelResource;
class ModelScene;

/// A single effect model that can be drawn by an EffectModelDrawMgr.
class EffectModelDrawUnit {
public:
    /// Describes the model and the resource it should be created from.
    struct CreateArg {
        u32 mNumViews;                  // 0x00
        u32 mCreateFlags;               // 0x04
        ModelScene* mScene;             // 0x08
        ModelResource* mModelResource;  // 0x10
        const char** mModelNames;       // 0x18
        s32 mNumModels;                 // 0x20
    };

    Model* mModel;  // 0x00
    u8 _08[0x50 - 0x08];
};

static_assert(sizeof(EffectModelDrawUnit) == 0x50, "EffectModelDrawUnit size mismatch");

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
