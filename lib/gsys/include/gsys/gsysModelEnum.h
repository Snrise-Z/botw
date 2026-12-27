#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// Enumerations naming the render-info parameters and render state values that are stored in a
/// .bfres material.
namespace ModelEnum {

/// Per-material rendering options selected by ModelUnit::enableRenderOption.
enum class RenderOption {
    ToolRendering = 16,
};

/// Per-view rendering options selected by ModelUnit::enableRenderViewOption.
enum class RenderViewOption {
    RenderToDepthShadow = 0,
    RenderToDepthShadowOnly = 1,
};

/// The kind of light data a render info light parameter refers to.
enum class LightMapType {
    Diffuse,
    Specular,
};

/// The render info booleans that can be enabled for a material. Each one corresponds to a bit of
/// the render info flag word.
enum class RenderInfoBool {
    DynamicDepthShadow,
    DynamicDepthShadowOnly,
    StaticDepthShadow,
    StaticDepthShadowOnly,
    CubeMap,
    CubeMapOnly,
    Bake,
    DynamicProjection,
    DynamicReflection,
};

/// The render info parameters that select a render state.
enum class RenderInfoState {
    RenderStateMode,
    RenderStateDisplayFace,
    RenderStateBlendMode,
    DepthTestEnable,
    DepthTestWrite,
    DepthTestFunc,
    AlphaTestEnable,
    AlphaTestFunc,
    AlphaTestValue,
    ColorBlendRgbSrcFunc,
    ColorBlendRgbDstFunc,
    ColorBlendRgbOp,
    ColorBlendAlphaSrcFunc,
    ColorBlendAlphaDstFunc,
    ColorBlendAlphaOp,
    ColorBlendConstColor,
};

/// The render mode a material is drawn with.
enum class RenderStateMode {
    Opaque,
    Mask,
    Translucent,
    Custom,
};

/// The faces a material is drawn for.
enum class DisplayFaceType {
    Both,
    Front,
    Back,
    None,
};

/// The blend mode of a material.
enum class BlendMode {
    None,
    Color,
    Logic,
};

/// The render pass a material belongs to.
enum class PassType {
    NoSetting,
    Seal,
    XluWater,
    ReducedBuffer,
};

/// The shader assignment type of a shape: the pass the shader program of the shape is used for.
enum class ShaderAssignType {
    /// The main pass of the model.
    Material,
    ZOnly,
    GBuffer,
    DepthSilhouette,
    Dilate,
    Reflection,
    SSSSS,
    CubeMap,
    DepthShadow,
    XluZPrePass,
    Visualize,
    User0,
    User1,
    User2,
    User3,
};

/// The render state a polygon offset is applied to.
enum class PolygonOffsetType {
    Opa = 1,
    Xlu = 2,
    Rev = 3,
};

/// The priority hint used to sort a model within a render queue.
enum class PriorityHintType {
    None,
    FieldGround,
    FieldWall,
    Vr,
    Player,
    Npc,
    Object,
    Effect,
};

}  // namespace ModelEnum

}  // namespace gsys
