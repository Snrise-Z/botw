#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureData;
}  // namespace agl

namespace gsys {

class ModelSceneContext;
class ParticleScene;

/// The component that owns the scene's particles.
class ModelScenePfx : public ModelSceneComponent, public agl::utl::IParameterObj {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    /// The argument passed to the HDR compose replacer callback.
    struct HDRComposeReplacerArg;

    ModelScenePfx();
    ~ModelScenePfx();

    void calcGPU();
    void calcGPUDrawBackGround() const;
    void calcGPUDrawBackGround(ModelSceneContext* context) const;
    /// Draws the depth of field effect with the colour texture of @a texture.
    void drawDOF(agl::DrawContext* draw_context, ModelSceneContext* context,
                 const agl::TextureData* texture) const;
    void drawGlareFilter(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    void drawFlareFilter(agl::DrawContext* draw_context, const ModelSceneContext& context,
                         const agl::TextureData& texture) const;
    void drawBloom(agl::DrawContext* draw_context, ModelSceneContext* context,
                   const agl::TextureData* texture) const;
    void drawAutoExposure(agl::DrawContext* draw_context, ModelSceneContext* context) const;

private:
    u8 _280[0x2e8 - 0x280];  // 0x280
};
KSYS_CHECK_SIZE_NX150(ModelScenePfx, 0x2e8);

}  // namespace gsys
