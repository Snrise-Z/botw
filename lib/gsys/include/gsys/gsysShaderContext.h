#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class Projection;
}  // namespace sead

namespace agl {
class UniformBlock;

namespace cull {
class ViewFrustumCulling;
}
}  // namespace agl

namespace gsys {

/// Holds the shader-side state (uniform blocks, context buffers) used while a model is drawn.
///
/// Only the members and methods needed by gsys::ModelRenderContext are modelled so far; the
/// remaining fields are not laid out yet.
class ShaderContext {
public:
    /// The argument passed to a shader context callback.
    /// The layout is not modelled yet; only the type is needed by the callbacks.
    struct CallbackArg;

    ShaderContext();
    ~ShaderContext();

    void initialize(int a, int b, sead::Heap* heap);
    void clear(int a, int b);

    /// Overrides the area environment values a view's shader uses.
    void setAreaOverride(int view_index, f32 blend, int value0, int value1);

    /// Declares and creates the context uniform block that \a block holds.
    static void createContextUBO(agl::UniformBlock* block, sead::Heap* heap);
    /// Declares and creates the environment uniform block that \a block holds.
    static void createEnvUBO(agl::UniformBlock* block, sead::Heap* heap);

    void calcGpuViewFlush(int view_index, const sead::Matrix34f& view_matrix,
                          const sead::Matrix44f& proj_matrix,
                          const agl::cull::ViewFrustumCulling& culling, bool a, bool b);

    /// Uploads the state the visualize shader draws with: the visualize mask split in two words,
    /// the mask of visualize types, a value, the bounds of the visualized range and the matrix.
    void calcGpuVisualize(u32 mask_low, u32 mask_high, u32 type_mask, u32 value, u32 min,
                          u32 center, u32 max, const sead::Matrix34f& matrix);

private:
    u8 _00[0x58];
};
KSYS_CHECK_SIZE_NX150(ShaderContext, 0x58);

}  // namespace gsys
