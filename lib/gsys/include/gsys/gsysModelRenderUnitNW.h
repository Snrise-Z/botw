#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelEnum.h"
#include "gsys/gsysModelRenderUnit.h"

namespace agl {
class DrawContext;
}

namespace agl::g3d {
class ModelShaderSampler;
}

namespace nn::g3d {
class MaterialObj;
class ShapeObj;
class SubMeshRange;
}  // namespace nn::g3d

namespace gsys {

class G3dResMaterialEx;
class G3dResShapeEx;
class ModelAssignRenderInfo;
class ModelShaderProgram;

/// A renderable unit backed by an nn::g3d model object.
class ModelRenderUnitNW : public ModelRenderUnit {
public:
    friend class ModelNW;

    ModelRenderUnitNW();
    ~ModelRenderUnitNW() override;

    bool initialize(const ModelUnit* unit, int unit_idx, sead::Heap* heap) override;

    int getType() const override;
    sead::SafeString getName() const override;
    bool isVisible() const override;
    int getMeshNum() const override;
    int getSubMeshNum(int mesh_index) const override;
    bool getSubMeshBoundAABB(int mesh_index, int sub_mesh_index,
                             sead::BoundBox3<float>* aabb) const override;
    void getBoundSphereImpl(sead::Sphere<sead::Vector3<float>>* sphere) const override;
    u32 getPassTextureBit() const override;
    bool calcViewFrustumCulling(int view_index, int mesh_index, int lod,
                                const agl::cull::ViewFrustumCulling& culling,
                                const nn::g3d::ViewVolume& view_volume, float* out) override;
    bool resetShader(sead::Heap* heap) override;
    void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const override;

    nn::g3d::ShapeObj* getShpObj() const;
    nn::g3d::MaterialObj* getMatObj() const;
    void setPolygonCtrl(u32 polygon_ctrl);
    u8 calcDisplayList(int lod);
    void activateInstance(agl::DrawContext* context, const ModelShaderProgram& shader_program,
                          const agl::g3d::ModelShaderSampler* sampler, int mesh_index,
                          int lod) const;

    void setDisplayListDirty();
    void createSubMeshInfo(sead::Heap* heap);
    static int getPriorityHintFromType(ModelEnum::PriorityHintType type, bool negative);

    G3dResShapeEx* getShapeData() const { return mShapeData; }

protected:
    /// Per-view state of the shape's sub mesh culling.
    struct SubMeshInfo {
        nn::g3d::SubMeshRange* mSubMeshRanges;  // 0x00
        nn::g3d::SubMeshRange* mSubMeshRange;   // 0x08
        u8 mLod;                                // 0x10
        u8 _11[0x7];                            // 0x11
    };
    KSYS_CHECK_SIZE_NX150(SubMeshInfo, 0x18);

    G3dResShapeEx* mShapeData;                                    // 0x20
    G3dResMaterialEx* mMaterialData;                              // 0x28
    u8 mPolygonCtrl;                                              // 0x30
    s8 mEnvObjSetIndex;                                           // 0x31
    u8 mShapeRenderState;                                         // 0x32
    u8 mBufferNum;                                                // 0x33
    u8 _34[0x4];                                                  // 0x34
    sead::UnsafeArray<ModelAssignRenderInfo*, 60> mDisplayLists;  // 0x38
    /// Two-bit priority hint for each display list slot, held packed in two words.
    u32 mSubMeshPriorities[2];  // 0x218
    u32 mPassTextureBit;        // 0x220
    u8 _224[0x4];               // 0x224
    SubMeshInfo* mSubMeshInfo;  // 0x228
    u8 mDisplayListDirtyMask;   // 0x230
    u8 mFlags;                  // 0x231
    /// The user uniform blocks that are set on the unit's material; bit N is for block N.
    u8 mUserUniformBlockMask;  // 0x232
    u8 _233;                   // 0x233
    s32 mLightMapIndices;      // 0x234
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNW, 0x238);

}  // namespace gsys
