#pragma once

#include <heap/seadHeap.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Effect/eftEffectModelData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class Actor;
}

namespace res {
class ModelResource;
}

namespace eft {

/// Manages the effect models that have been registered by actors and renderers.
class EffectModelMgr {
public:
    /// Registers the effect model described by the given resource and name. Returns the entry the
    /// model was registered under, or null if it could not be registered.
    EffectModelData* entry(sead::Heap* heap, act::Actor* actor, res::ModelResource* model_res,
                           const char* name);

    /// Requests the model to be deleted and logs the operation.
    bool requestDeleteModel(act::Actor* actor, EffectModelData* data);

    /// Releases the model and logs the operation.
    bool release(act::Actor* actor, EffectModelData* data);

    void drawDebugInfo();

private:
    bool mDebugEnabled;             // 0x00
    u8 _01[0x7];                    // 0x01
    sead::CriticalSection mMutex;   // 0x08
    sead::CriticalSection mMutex2;  // 0x48
    EffectModelData mModels[64];    // 0x88
};

KSYS_CHECK_SIZE_NX150(EffectModelMgr, 0xec88);

}  // namespace eft
}  // namespace ksys
