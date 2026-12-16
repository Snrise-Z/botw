#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>
#include <utility/aglParameterIO.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl::env {
class EnvObjMgr;
class EnvObjSetMgr;
}  // namespace agl::env

namespace agl::utl {
class INamedObjMgr;
}

namespace gsys {

class ModelNW;
class ModelSceneContext;

/// The component that owns the scene's global illumination.
class ModelSceneGI : public ModelSceneComponent, public agl::utl::IParameterIO {
public:
    struct CalcLightPrePassCallbackArg;

    struct CreateArg {
        CreateArg();

        u32 mNumViews;                                   // 0x00
        agl::lght::LightMapMgr::CreateArg mLightMapArg;  // 0x08
        agl::env::EnvObjMgr* mEnvObjMgr;                 // 0x28
        agl::utl::INamedObjMgr* mSnapshotObjMgr;         // 0x30
        agl::env::EnvObjSetMgr* mEnvObjSetMgr;           // 0x38
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x40);

    ModelSceneGI();
    ~ModelSceneGI();

    void initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);
    void calcGPU();
    void calcGPUDrawBackGround() const;
    bool isCubeMapReady() const;
    /// True if the scene renders a planar reflection.
    bool isPlanarReflectionEnabled() const;
    void setSceneMaterial(ModelNW* model);

    /// Unbinds the locational light manager's light pre-pass callback.
    void resetCalcLightPrePassCallback() {
        new (&mCalcLightPrePassCallback) sead::AnyDelegate1<CalcLightPrePassCallbackArg&>;
    }

private:
    u8 _420[0x690 - 0x420];  // 0x420
    /// Callback run while calculating the light pre-pass; bound by LocationalLightMgr.
    sead::AnyDelegate1<CalcLightPrePassCallbackArg&> mCalcLightPrePassCallback;  // 0x690
};
KSYS_CHECK_SIZE_NX150(ModelSceneGI, 0x6b0);

}  // namespace gsys
