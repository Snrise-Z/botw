#pragma once

#include <basis/seadTypes.h>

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

}  // namespace gsys
