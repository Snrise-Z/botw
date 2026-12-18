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

namespace pfx {
class Bloom;
}
}  // namespace agl

namespace gsys {

class ModelSceneContext;
class ModelSceneGI;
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

    /// Updates the particles of the scene for the given global illumination and fade value.
    void calc(const ModelSceneGI& gi, f32 fade, bool param);
    void calcView(const ModelSceneContext& context, bool param);

    void calcGPU();
    void calcGPUDrawBackGround() const;
    void calcGPUDrawBackGround(ModelSceneContext* context) const;
    /// True if the bloom effect is enabled for the view with the given index; -1 asks for all
    /// views.
    bool isBloomEnabled(s32 view_index) const;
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
    friend class ModelScene;

    u8 _280[0x288 - 0x280];   // 0x280
    agl::pfx::Bloom* mBloom;  // 0x288
    u8 _290[0x2e8 - 0x290];   // 0x290
};
KSYS_CHECK_SIZE_NX150(ModelScenePfx, 0x2e8);

}  // namespace gsys
