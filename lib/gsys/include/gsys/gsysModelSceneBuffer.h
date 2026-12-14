#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace gsys {

class GPUStressAnalyzer;
class ModelSceneContext;

/// The component that owns the scene's render buffers.
class ModelSceneBuffer : public ModelSceneComponent {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    ModelSceneBuffer();
    ~ModelSceneBuffer();

    void initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);
    void preCalcView(ModelSceneContext* context) override;
    void calc(bool param, GPUStressAnalyzer* analyzer);
    void attachHostIO(sead::hostio::Node* node) override;

private:
    u8 _250[0x1728 - 0x250];  // 0x250
};
KSYS_CHECK_SIZE_NX150(ModelSceneBuffer, 0x1728);

}  // namespace gsys
