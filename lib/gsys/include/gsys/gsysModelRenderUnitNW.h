#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelEnum.h"
#include "gsys/gsysModelRenderUnit.h"

namespace gsys {

class G3dResShapeEx;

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

    void setDisplayListDirty();
    void createSubMeshInfo(sead::Heap* heap);
    int getPriorityHintFromType(ModelEnum::PriorityHintType type, bool negative);

    G3dResShapeEx* getShapeData() const { return mShapeData; }

protected:
    G3dResShapeEx* mShapeData;  // 0x20
    void* mMaterialData;        // 0x28
    u16 _30;                    // 0x30
    u8 _32;                     // 0x32
    u8 _33;                     // 0x33
    u8 _34[0x4];                // 0x34
    void* mDisplayLists[60];    // 0x38
    /// Two-bit priority hint for each display list slot, held packed in two words.
    u32 mSubMeshPriorities[2];  // 0x218
    u8 _220[0x8];               // 0x220
    void* mSubMeshInfo;         // 0x228
    u8 mDisplayListDirtyMask;   // 0x230
    u8 _231;                    // 0x231
    u8 _232;                    // 0x232
    u8 _233;                    // 0x233
    int _234;                   // 0x234
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNW, 0x238);

}  // namespace gsys
