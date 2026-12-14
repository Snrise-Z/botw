#include <gsys/gsysModelSharedResource.h>

#include <gsys/gsysShaderContext.h>

namespace gsys {

/// The values are written by the constructor, so the static lives in .bss like in the original. The
/// compiler folds the twelve stores into vector stores, hence the NON_MATCHING note on
/// createInstance.
sead::Matrix34f ModelSharedResource::sDefaultMtx;

namespace {

const char* const cRenderInfoLightNames[] = {
    "gsys_light_diffuse",
    "gsys_light_specular",
};

const char* const cRenderInfoBoolNames[] = {
    "gsys_dynamic_depth_shadow",
    "gsys_dynamic_depth_shadow_only",
    "gsys_static_depth_shadow",
    "gsys_static_depth_shadow_only",
    "gsys_cube_map",
    "gsys_cube_map_only",
    "gsys_bake",
    "gsys_dynamic_projection",
    "gsys_dynamic_reflection",
};

const char* const cRenderInfoStateNames[] = {
    "gsys_render_state_mode",          "gsys_render_state_display_face",
    "gsys_render_state_blend_mode",    "gsys_depth_test_enable",
    "gsys_depth_test_write",           "gsys_depth_test_func",
    "gsys_alpha_test_enable",          "gsys_alpha_test_func",
    "gsys_alpha_test_value",           "gsys_color_blend_rgb_src_func",
    "gsys_color_blend_rgb_dst_func",   "gsys_color_blend_rgb_op",
    "gsys_color_blend_alpha_src_func", "gsys_color_blend_alpha_dst_func",
    "gsys_color_blend_alpha_op",       "gsys_color_blend_const_color",
};

const char* const cRenderStateModeNames[] = {
    "opaque",
    "mask",
    "translucent",
    "custom",
};

const char* const cDisplayFaceTypeNames[] = {
    "both",
    "front",
    "back",
    "none",
};

const char* const cBlendModeNames[] = {
    "none",
    "color",
    "logic",
};

const char* const cPriorityHintTypeNames[] = {
    "none", "field_ground", "field_wall", "vr", "player", "npc", "object", "effect",
};

const char* const cPassTypeNames[] = {
    "no_setting",
    "seal",
    "xlu_water",
    "reduced_buffer",
};

constexpr s32 cNumPriorityHintTypes = 8;

}  // namespace

ModelSharedResource::ModelSharedResource() {
    sDefaultMtx =
        sead::Matrix34f(0.5f, -0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, -0.0f, -0.0f, 1.0f, 0.0f);
}

ModelSharedResource::~ModelSharedResource() = default;

void ModelSharedResource::initialize(sead::Heap* heap) {
    mInstanceUBO.startDeclare(7, heap);
    mInstanceUBO.declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    mInstanceUBO.declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);

    mBlock4.startDeclare(1, heap);
    mBlock4.declare_(agl::UniformBlock::Type_Vec4, 16, 0, 1);
    mBlock4.create(heap, 1, 1);

    ShaderContext::createContextUBO(&mBlock0, heap);
    ShaderContext::createEnvUBO(&mBlock1, heap);

    mBlock2.startDeclare(8, heap);
    mBlock2.declare_(agl::UniformBlock::Type_Bool, 6, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_Bool, 6, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_Bool, 6, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    mBlock2.declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
}

sead::SafeString ModelSharedResource::getRenderInfoEnvObjSetName() {
    return "gsys_env_obj_set";
}

sead::SafeString ModelSharedResource::getRenderInfoLightName(ModelEnum::LightMapType type) {
    return cRenderInfoLightNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getRenderInfoPassName() {
    return "gsys_pass";
}

sead::SafeString ModelSharedResource::getRenderInfoBoolName(ModelEnum::RenderInfoBool type) {
    return cRenderInfoBoolNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getRenderInfoStateName(ModelEnum::RenderInfoState type) {
    return cRenderInfoStateNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getRenderStateModeName(ModelEnum::RenderStateMode type) {
    return cRenderStateModeNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getDisplayFaceTypeName(ModelEnum::DisplayFaceType type) {
    return cDisplayFaceTypeNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getBlendModeName(ModelEnum::BlendMode type) {
    return cBlendModeNames[static_cast<u32>(type)];
}

sead::SafeString ModelSharedResource::getRenderInfoPriorityHintName() {
    return "gsys_priority_hint";
}

ModelEnum::PriorityHintType ModelSharedResource::getPriorityHintType(const sead::SafeString& name) {
    for (s32 i = 0; i < cNumPriorityHintTypes; ++i) {
        if (name.isEqual(cPriorityHintTypeNames[i]))
            return static_cast<ModelEnum::PriorityHintType>(i);
    }

    return ModelEnum::PriorityHintType::None;
}

sead::SafeString ModelSharedResource::getRenderInfoPriorityName() {
    return "gsys_priority";
}

bool ModelSharedResource::isRenderInfoBoolEnabled(const sead::SafeString& name) {
    return name.cstr()[0] == '1';
}

sead::SafeString ModelSharedResource::getPassTypeName(ModelEnum::PassType type) {
    return cPassTypeNames[static_cast<u32>(type)];
}

// NON_MATCHING: the macro-generated function is identical apart from the twelve stores that
// initialise the default matrix above, which this compiler folds into vector stores instead of the
// original's scalar stores. The values and the singleton handling are the same.
SEAD_SINGLETON_DISPOSER_IMPL(ModelSharedResource)

}  // namespace gsys
