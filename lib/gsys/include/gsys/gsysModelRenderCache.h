#pragma once

#include <basis/seadTypes.h>
#include <common/aglShaderLocation.h>
#include <gfx/seadColor.h>
#include <gfx/seadGraphicsContext.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
class TextureSampler;
class UniformBlock;
}  // namespace agl

namespace agl::cull {
class OcclusionQuery;
}  // namespace agl::cull

namespace gsys {

class G3dResShapeEx;
class G3dResShaderProgramEx;
class ModelRenderContext;
class ModelRenderStatistics;
class ModelRenderUnitNW;

namespace ModelEnum {
enum class ShaderAssignType;
}  // namespace ModelEnum

/// A container that holds the GPU resources (shader programs, display lists, render state) that one
/// render unit needs to draw. Only the parts needed by the render units and by
/// ModelRenderContext::draw are modelled so far.
class ModelRenderCache {
    friend class ModelRenderContext;
    friend class ModelRenderUnitNWArray;
    friend class ModelScene;
    friend class ModelUnitDrawArray;
    friend class VfxDrawProcedural;

public:
    /// The flags of the cache. Bit 0 makes the draw loop of ModelRenderContext::draw load the
    /// occlusion query of a render unit into the cache; bit 5 makes the draw of a render unit
    /// query the validity of the shape's display list.
    enum Flag {
        Flag_LoadOcclusionQuery = 1 << 0,
        Flag_UseMaterialRenderState = 1 << 1,
        Flag_UseMaterialDepth = 1 << 4,
        Flag_UseDisplayList = 1 << 5,
        Flag_ForceBlend = 1 << 6,
    };

    ModelRenderCache(agl::DrawContext* draw_context, const ModelRenderContext* context,
                     sead::BitFlag<u32> mask, u32 flags, ModelEnum::ShaderAssignType assign_type,
                     u32 pass_flags, u32 option_flags, u32 render_option, u32 draw_obj_index,
                     ModelRenderStatistics* statistics);
    ~ModelRenderCache();

    bool loadResource(const ModelRenderUnitNW* unit);

    /// Discards the render state that was applied to the current shader variation.
    void reset();

    void setBlendMask(u32 mask);
    void setChannelMask(u32 mask);
    void setForceBlendColor(const sead::Color4f& color);
    void setPassViewProjIndex(int index);
    void setRenderStateBit(u32 bit);
    void loadOcclusionQuery(const agl::cull::OcclusionQuery* query);

    static void setGraphicsContextToPolygonCtrl(sead::GraphicsContext* context, u32 polygon_ctrl);

    /// The shader assignment the cache was created for. It selects the priority hint that is used
    /// together with the render unit's per-shape hints.
    u8 getShaderAssignType() const { return mShaderAssignType; }

    /// The index of the view/projection pair the cache is drawn with.
    u8 getPassViewProjIndex() const { return mPassViewProjIndex; }

private:
    enum PassFlag : u32 {
        PassFlag_IgnoreDrawn = 1 << 1,
        PassFlag_ForceDepthWrite = 1 << 11,
        PassFlag_SkipApply = 1 << 15,
        PassFlag_IgnoreMaterialState = 1 << 16,
        PassFlag_DisableDepthWrite = 1 << 17,
        PassFlag_DepthClamp = 1 << 21,
    };

    /// The pass option flags the cache was created for.
    u32 mPassFlags;                      // 0x00
    sead::BitFlag<u32> mMask;            // 0x04
    u32 mFlags;                          // 0x08
    u32 mDrawObjIndex;                   // 0x0c
    const ModelRenderContext* mContext;  // 0x10
    agl::DrawContext* mDrawContext;      // 0x18
    u8 mViewIndex;                       // 0x20
    u8 mShaderAssignType;                // 0x21
    u8 mOptionFlags;                     // 0x22
    u8 mPriority;                        // 0x23
    agl::UniformBlock* mContextRenderUBO;  // 0x28
    u8 mPolygonOffsetIndex;                // 0x30
    u8 mPolygonCtrl;                       // 0x31
    u8 mRenderStateBit;                  // 0x32
    s8 mShaderVariation;                 // 0x33
    s8 mEnvObjSetIndex;                  // 0x34
    u8 mBlendMask;                       // 0x35
    u16 mRenderFlags;                    // 0x36: ModelRenderCache::Flag
    s8 mLodLevel;                        // 0x38
    u8 mPassViewProjIndex;               // 0x39
    u8 _3a[0x3c - 0x3a];                 // 0x3a
    /// The colour channel mask of the current render state; setRenderStateBit() copies it into
    /// mGraphicsContext.
    u32 mChannelMask;     // 0x3c
    s32 mSamplerHash;     // 0x40
    /// The pass textures that were pushed when the cache was created.
    const agl::TextureSampler* mPassTextures[29];  // 0x48
    u8 _130[0x148 - 0x130];                        // 0x130
    s32 mUniformBlockHash;                         // 0x148
    agl::ShaderLocation mUniformBlockLocations[15];  // 0x14c
    s32 mPassIndex;                                // 0x188
    /// Constant blend colour, with RGB premultiplied by alpha.
    sead::Color4f mForceBlendColor;  // 0x18c
    /// The occlusion query the current draw tests, or nullptr.
    const agl::cull::OcclusionQuery* mOcclusionQuery;  // 0x1a0
    /// The shape data of the render unit loadResource() last loaded.
    G3dResShapeEx* mLoadedShape;  // 0x1a8
    /// The shader program the last loaded shape is assigned to.
    G3dResShaderProgramEx* mLoadedShaderProgram;  // 0x1b0
    u8 _1b8[0x1c8 - 0x1b8];                       // 0x1b8
    /// The render state that is applied while a render unit is drawn.
    sead::GraphicsContext mGraphicsContext;  // 0x1c8
    /// The write cursor of the model work buffer slot that the cache draws into.
    void* mWorkBufferPtr;                // 0x240
    u32 mWorkBufferFreeSize;             // 0x248
    u8 _24c[0x250 - 0x24c];              // 0x24c
    ModelRenderStatistics* mStatistics;  // 0x250
};
KSYS_CHECK_SIZE_NX150(ModelRenderCache, 0x258);

}  // namespace gsys
