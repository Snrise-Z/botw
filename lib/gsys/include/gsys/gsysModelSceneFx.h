#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl::env {
class EnvObjMgr;
}

namespace gsys {

/// The component that owns the scene's post effects.
class ModelSceneFx : public ModelSceneComponent, public agl::utl::IParameterObj {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    ModelSceneFx();
    ~ModelSceneFx();

    void initialize(const CreateArg& arg, agl::env::EnvObjMgr* env_obj_mgr, sead::Heap* heap,
                    sead::Heap* heap2);
    void calcGPU();

private:
    u8 _280[0x2e0 - 0x280];  // 0x280
};
}  // namespace gsys
