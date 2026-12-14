#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"
#include "gsys/gsysOfxRig.h"

namespace sead {
class Heap;
}

namespace agl::env {
class EnvObjMgr;
}

namespace agl::fx {
class OccludedEffectMgr;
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

    /// Owns the pools of occluded effect instances and model hooks used by one effect rig type.
    template <typename Rig, typename Impl>
    class OfxResMgr {
    public:
        OfxResMgr() = default;
        virtual ~OfxResMgr();

        void initialize(int num_objs, int num_hooks, agl::env::EnvObjMgr* env_obj_mgr,
                        agl::fx::OccludedEffectMgr* occluded_effect_mgr, sead::Heap* heap);
        void update();

    private:
        sead::PtrArray<typename OfxRig<Impl>::OfxHook> mFreeHooks;    // 0x08
        sead::PtrArray<typename OfxRig<Impl>::OfxHook> mActiveHooks;  // 0x18
        sead::PtrArray<typename OfxRig<Impl>::OfxObj> mFreeObjs;      // 0x28
        sead::PtrArray<typename OfxRig<Impl>::OfxObj> mActiveObjs;    // 0x38
        s32 mNumHooks = 0;                                            // 0x48
        typename OfxRig<Impl>::OfxHook* mHookArray = nullptr;         // 0x50
        s32 mNumObjs = 0;                                             // 0x58
        typename OfxRig<Impl>::OfxObj* mObjArray = nullptr;           // 0x60
    };

private:
    u8 _280[0x2e0 - 0x280];  // 0x280
};
}  // namespace gsys
