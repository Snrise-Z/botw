#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>

namespace sead {
class Heap;
}

namespace gsys {

class ModelScene;

/// Adjusts the rendering load of the GPU stress test by tweaking a rendering parameter.
class GPUStressAnalyzer : public sead::hostio::Node {
public:
    /// Common interface of the individual adjustors: each one implements how it reacts to a
    /// pre-calculation pass, a calculation, and a restore pass.
    class Adjustor {
    public:
        virtual void init(sead::Heap* heap) = 0;
        virtual void calc() = 0;
        virtual void preCalcImpl_(s32 view_index, ModelScene* scene, bool param) = 0;
        virtual void postCalcImpl_(s32 view_index, ModelScene* scene) = 0;
        virtual void restoreImpl_(s32 view_index, ModelScene* scene) = 0;
    };

    class AdjustorFrameScale;

    class AdjustorFXAA;

    /// Adjusts the light pre-pass value.
    class AdjustorLPP : public Adjustor {
    public:
        void init(sead::Heap* heap) override;
        void calc() override;
        void preCalcImpl_(s32 view_index, ModelScene* scene, bool param) override;
        void postCalcImpl_(s32 view_index, ModelScene* scene) override;
        void restoreImpl_(s32 view_index, ModelScene* scene) override;

    private:
        u32 _8 = 0;             // 0x08
        f32 mMinValue = 15.0f;  // 0x0c
        f32 mValue = 20.0f;     // 0x10
    };

    GPUStressAnalyzer();
    virtual ~GPUStressAnalyzer();

    void initialize(sead::Heap* heap);
    void calc(sead::PtrArray<ModelScene>* scenes);
};

}  // namespace gsys
