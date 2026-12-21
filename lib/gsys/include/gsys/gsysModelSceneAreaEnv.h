#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"
#include "gsys/gsysModelSceneEnv.h"

namespace agl {
class ShaderProgram;
}

namespace nn::g3d {
class ResModel;
}

namespace sead {
class Heap;
}

namespace gsys {

class ModelResource;

/// The component that owns the scene's area environments.
class ModelSceneAreaEnv : public ModelSceneComponent {
public:
    /// The counts of the model data the area environment is built from.
    struct InitializeArg {
        s32 mMaterialNum;  // 0x00
        s32 mShapeNum;     // 0x04
    };

    /// The area environment of one material of the model.
    class AreaEnv {
    public:
        u32 mPrincipalIndex[5];  // 0x00
        s32 mMaterialIndex;      // 0x14
        u32 mFlags;              // 0x18
        sead::Color4f mColor;    // 0x1c
        /// The exposure value the material's "gsys_areaenv_ExtConfExposure" user data holds.
        f32 mExposure;  // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(AreaEnv, 0x30);

    /// The precomputed inverse transform of one shape of the model, used to test positions.
    class ShapeEnv {
    public:
        sead::Matrix34f mInvMtx;  // 0x00
        sead::Vector3f mSize;     // 0x30
    };
    KSYS_CHECK_SIZE_NX150(ShapeEnv, 0x3c);

    /// One shape hit of the per-core work lists used while sampling the environment.
    class ShapeHit {
    public:
        f32 mDistance;    // 0x00
        s32 mShapeIndex;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(ShapeHit, 0x08);

    /// The per-core work list used while sampling the environment.
    using ShapeWorkList = sead::FixedObjArray<ShapeHit, 32>;
    KSYS_CHECK_SIZE_NX150(ShapeWorkList, 0x220);

    /// The sampled area environment of a position.
    class PositionEnv {
    public:
        /// The index of the first area environment the position resolves to.
        s32 mAreaEnvIndex0;  // 0x00
        /// The index of the second area environment the position resolves to.
        s32 mAreaEnvIndex1;  // 0x04
        /// The blend factor of the two area environments the position resolves to.
        f32 mBlend;  // 0x08
        u32 _0c;     // 0x0c
        u32 _10;     // 0x10
        u32 _14;     // 0x14
        u32 _18;     // 0x18
        u32 _1c;     // 0x1c
        u32 _20;     // 0x20
    };
    KSYS_CHECK_SIZE_NX150(PositionEnv, 0x24);

    ModelSceneAreaEnv();
    virtual ~ModelSceneAreaEnv();

    void initialize(const InitializeArg& arg, sead::Heap* heap1, sead::Heap* heap2);
    void setResource(const nn::g3d::ResModel* res_model);

    void buildEnv();
    void getConfig();

    const AreaEnv* getAreaEnv(u32 index, u32 view) const;
    const AreaEnv* getDefaultAreaEnv(u32 index) const;
    s32 getPrincipalIndex(u32 index) const;

    bool getEnv(PositionEnv* env, const sead::Vector3f& pos, const sead::Vector3f& dir) const;
    bool getEnv(PositionEnv* env, const sead::Vector3f& pos) const;
    bool getEnvOBB(PositionEnv* env, const sead::Vector3f& pos) const;
    bool getEnvAABB(PositionEnv* env, const sead::Vector3f& pos) const;

    void drawCube(agl::DrawContext* draw_context, const sead::Matrix44f& view_mtx,
                  const sead::Matrix34f& mtx, const sead::Color4f& color) const;
    void drawWireCube(agl::DrawContext* draw_context, const sead::Matrix44f& view_mtx,
                      const sead::Matrix34f& mtx, const sead::Color4f& color, f32 line_width) const;
    void drawDebug(agl::DrawContext* draw_context, const ModelSceneContext& context) const;

private:
    friend class ModelDynamicEnvInfo;
    friend class ModelSceneEnv;

    ModelResource* mModelResource;       // 0x250
    const nn::g3d::ResModel* mResModel;  // 0x258
    void* mOwnedBuffer;                  // 0x260: released when bit 0 of mFlags is set
    f32 mLineWidth;                      // 0x268
    u32 mFlags;                          // 0x26c
    const ModelSceneEnv::AreaEnvGetter* mAreaEnvGetter;  // 0x270
    s32 mPrincipalIndex[5];                              // 0x278
    f32 mVirtualDistance;                                // 0x28c
    AreaEnv mDefaultAreaEnv[2];                          // 0x290
    s32 mAreaEnvNum;                                     // 0x2f0
    s32 mAreaEnvSetNum;                                  // 0x2f4
    AreaEnv* mAreaEnv;                                   // 0x2f8
    s32 mShapeEnvNum;                                    // 0x300
    ShapeEnv* mShapeEnv;                                 // 0x308
    s32 mShapeWorkListNum;                               // 0x310
    ShapeWorkList* mShapeWorkList;                       // 0x318
    sead::FixedSafeString<260> mAreaEnvName;             // 0x320
    sead::FixedSafeString<260> mAreaEnvKeyName;          // 0x438
    bool mExposureEnable;                                // 0x550
    agl::ShaderProgram* mShaderProgram;                  // 0x558
    agl::VertexAttribute mVertexAttribute;               // 0x560
};
KSYS_CHECK_SIZE_NX150(ModelSceneAreaEnv, 0x740);

}  // namespace gsys
