#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <nn/g3d/g3d_World.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelUnitDrawArray.h"

namespace agl {
class UniformBlock;

namespace cull {
class OcclusionQuery;
}  // namespace cull
}  // namespace agl

namespace sead {
class Heap;
}

namespace gsys {

namespace ModelEnum {
enum class ShaderAssignType;
enum class RenderOption;
enum class RenderViewOption;
}  // namespace ModelEnum

class MemBuffer;
class ModelRenderData;
class ModelRenderUnit;
class ModelQueueResult;
class ModelScene;
class ModelSceneShadow;
class ModelViewData;
class ModelViewLodData;

/// Argument passed to the callbacks a renderer runs while it queues a model unit. Only the flag
/// used by the decompiled callbacks is modelled so far.
class ModelUnitCallbackArg {
public:
    u8 _0[0x80];  // 0x00
    /// Non-zero while the model unit is being drawn for the cluster.
    bool mIsVisible;  // 0x80
};

using ModelUnitCallback = sead::IDelegate1<const ModelUnitCallbackArg&>;
using ModelUnitCallbackStorage = sead::AnyDelegate1<const ModelUnitCallbackArg&>;

class ModelUnit {
    SEAD_RTTI_BASE(ModelUnit)
public:
    enum class BoolType {
        /// The unit is playing back a skeletal animation.
        SkeletalAnimation = 0,
        /// The unit's local matrices have to be updated.
        LocalMatrixUpdate = 1,
    };

    /// Extra arguments passed down from the caller that is branching into a model unit.
    struct BranchArg;

    /// Scratch data that the model scene keeps for a unit while the unit's render units are being
    /// queued.
    struct QueueData {
        u8 _0[0x0a];
        /// Views in which an occluded shape still has to be registered for drawing.
        u16 mOcclusionViewMask;  // 0x0a
        u8 _0c[0x78 - 0x0c];
        /// The bound of the unit that is queued for drawing.
        sead::Vector4f mUnitBound;  // 0x78
    };

    enum class Flag {
        Dirty = 1,
        HasViewData = 2,
        DebugWorldCallback = 4,
        DebugDrawCallback = 8,
    };

    enum class Attribute {
        OcclusionQuery = 1,
        ViewFrustrumCulling = 2,
        LodCalculation = 4,
        ShapeCulling = 8,
        BufferSwap = 0x10,
    };

    enum class ORFlag {
        Force = 1,
    };

    /// Per-material state used by the renderer.
    struct MaterialInfo {
        u32 mRenderOptionMask;  // 0x00
        u16 mXluZPrePassID;     // 0x04
        u16 mFlags;             // 0x06
        u16 mUserQueueMask;     // 0x08
        u8 mRenderStateBit;     // 0x0a
    };
    KSYS_CHECK_SIZE_NX150(MaterialInfo, 0xc);

    /// Per-view, per-material state used by the renderer.
    struct ViewMaterialInfo {
        u16 mShapeMask;             // 0x00
        u16 mRenderViewOptionMask;  // 0x02
        u8 mVisibleFlags;           // 0x04
        u8 _05[0x08 - 0x05];
        u32 mShapeCullingMask;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ViewMaterialInfo, 0xc);

    ModelUnit();
    virtual ~ModelUnit();

    virtual ModelUnitDrawArray* createDrawArray(const ModelUnitDrawArray::CreateArg& arg,
                                                sead::Heap* heap);

    virtual sead::SafeString getName() const;

    virtual int getBoneNum() const;
    virtual int searchBoneIndex(const sead::SafeString& bone_name) const;
    virtual sead::SafeString getBoneName(int bone_idx) const;
    virtual void setBoneLocalMatrix(const sead::Matrix34f& matrix, const sead::Vector3f& pos,
                                    int bone_idx);
    virtual void setBoneLocalRTMatrix(const sead::Matrix34f& matrix, int bone_idx);
    virtual void setBoneLocalScale(const sead::Vector3f& scale, int bone_idx);
    virtual void getBoneLocalMatrix(sead::Matrix34f* matrix, sead::Vector3f* scale,
                                    int bone_idx) const;
    virtual void setBoneWorldMatrix(const sead::Matrix34f& matrix, int bone_idx);
    virtual void getBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const;
    virtual sead::Matrix34f* getBoneWorldMatrixPtr(int bone_idx) const;
    virtual void safeGetBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const;
    virtual void setBoneVisible(int bone_idx, bool visible);
    virtual bool isBoneVisible(int bone_idx) const;
    virtual int getBoneParentIndex(int bone_idx) const;
    virtual void copyBoneLocalMatrixTo(gsys::ModelUnit* target) const;
    virtual void copyBoneWorldMatrixTo(gsys::ModelUnit* target) const;
    virtual void clearBoneLocalMatrix();

    virtual int getMaterialNum() const = 0;
    virtual int searchMaterialIndex(const sead::SafeString& material_name) const;
    virtual sead::SafeString getMaterialName(int material_idx) const;

    virtual int searchMaterialParamIndex(int material_idx,
                                         const sead::SafeString& param_name) const;
    virtual sead::SafeString getMaterialParamName(int material_idx, int param_idx) const;

    virtual bool getMaterialParamBool(int material_idx, int param_idx) const;
    virtual void setMaterialParamBool(int material_idx, int param_idx, bool value);

    virtual int getMaterialParamInt(int material_idx, int param_idx) const;
    virtual void setMaterialParamInt(int material_idx, int param_idx, int value);

    virtual u32 getMaterialParamU32(int material_idx, int param_idx) const;
    virtual void setMaterialParamU32(int material_idx, int param_idx, u32 value);

    virtual float getMaterialParamF32(int material_idx, int param_idx) const;
    virtual void setMaterialParamF32(int material_idx, int param_idx, float value);

    virtual const sead::Vector2f& getMaterialParamVector2f(int material_idx, int param_idx) const;
    virtual void setMaterialParamVector2f(int material_idx, int param_idx,
                                          const sead::Vector2f& value);

    virtual const sead::Vector3f& getMaterialParamVector3f(int material_idx, int param_idx) const;
    virtual void setMaterialParamVector3f(int material_idx, int param_idx,
                                          const sead::Vector3f& value);

    virtual const sead::Vector4f& getMaterialParamVector4f(int material_idx, int param_idx) const;
    virtual void setMaterialParamVector4f(int material_idx, int param_idx,
                                          const sead::Vector4f& value);

    virtual const sead::Color4f& getMaterialParamColor4f(int material_idx, int param_idx) const;
    virtual void setMaterialParamColor4f(int material_idx, int param_idx,
                                         const sead::Color4f& value);

    virtual sead::Color4f getMaterialParamColor3f(int material_idx, int param_idx) const;
    virtual void setMaterialParamColor3f(int material_idx, int param_idx,
                                         const sead::Color4f& value);

    virtual void getMaterialParamTexSRT(int material_idx, int param_idx, sead::Vector2f* scale,
                                        float* rotate, sead::Vector2f* translate) const;
    virtual void setMaterialParamTexSRT(int material_idx, int param_idx,
                                        const sead::Vector2f& scale, float rotate,
                                        const sead::Vector2f& translate);

    virtual sead::Matrix34f* getMaterialParamEffectMatrixPtr(int material_idx, int param_idx) const;
    virtual void setMaterialParamEffectMatrixPtr(int material_idx, int param_idx,
                                                 sead::Matrix34f* matrix);

    virtual float getMaterialParamXluAlpha(int material_idx, int param_idx) const;
    virtual bool setMaterialParamXluAlpha(int material_idx, int param_idx, float xlu_alpha);

    virtual void clearMaterialParameter(int material_idx);
    virtual void clearTexture(int unk);

    virtual void setMaterialVisible(int material_idx, bool visible);
    virtual bool isMaterialVisible(int material_idx) const;

    virtual void setMaterialShaderAssignVariation(int material_idx,
                                                  ModelEnum::ShaderAssignType assign_type, int);

    virtual int getShapeNum() const = 0;

    virtual ModelRenderUnit* getModelRenderUnit(int idx) = 0;
    virtual const ModelRenderUnit* getModelRenderUnit(int idx) const = 0;

    virtual void* createSubMeshRangeBuffer(sead::Heap* heap) const;
    virtual void setSubMeshRangeBuffer(int, void*);
    virtual void setSubMeshRangeBufferVisible(int, int, const bool*);

    virtual int countPolygonNum() const;

    virtual int getViewNum() const;
    virtual void calcBoundAABB(sead::BoundBox3f* aabb, bool) const;

    virtual bool isDefaultRenderOptionEnabled(int, ModelEnum::RenderOption) const;
    virtual bool isDefaultRenderViewOptionEnabled(int, ModelEnum::RenderViewOption, int) const;

    virtual void setUserUniformBlock(int, agl::UniformBlock* block);

    virtual void enableReverseCulling(int, bool enable);
    virtual bool isReverseCullingEnabled(int) const;

    virtual void setLodLevelNum(int lod_level_num);

    virtual bool check(BoolType) const;
    virtual void calcBounding();
    virtual void bind(const ModelScene* scene);
    virtual void bindResource();
    virtual void syncResource();
    virtual void unbindResource();
    virtual void calcWorld(const sead::Matrix34f&, const sead::Vector3f&);
    virtual void postCalcWorld(const ModelScene* scene, u32, u32,
                               const ModelViewData* model_view_data, int);
    virtual void calcBeforeDraw(ModelScene* scene, const gsys::ModelViewData* model_view_data, int);
    virtual void forceCalcDrawSetup();
    virtual bool setUpMaterialImpl(int, sead::Heap* heap);

    // Non-virtual methods.
    bool setUpModelUnit(sead::Heap* heap);
    bool setUpModelUnit(MemBuffer* buffer, sead::Heap* heap);
    void setLodParameter(float lod0, float lod1, int view_index);
    void setXluAlpha(float alpha, int material_idx, int view_index);
    bool setUpMaterialAndShape(int material_idx, sead::Heap* heap);
    void enableRenderViewOption(int material_idx, ModelEnum::RenderViewOption option, bool enabled,
                                int view_index);
    void gatherVisibleModelRenderUnit();
    void setMaterialVisibleAll(bool visible);

    void setShaderAssignVariation(ModelEnum::ShaderAssignType assign_type, int value);
    void setXluZPrePassID(int id);
    /// Clears @a attribute from the unit's attribute flags.
    void resetAttribute(Attribute attribute) { mAttributeFlags.reset(attribute); }
    /// Selects the frustum culling object the unit is culled against.
    void setFrustumCullingIndex(u8 index) { mFrustumCullingIndex = index; }
    void enableReverseCulling(bool enable);
    void enableUserQueueFlag(int flag_index, bool enable);
    void enableRenderOption(ModelEnum::RenderOption option, bool enable);
    void resetRenderOption(ModelEnum::RenderOption option);
    void enableRenderViewOption(ModelEnum::RenderViewOption option, bool enable, int view_index);
    void resetRenderViewOption(ModelEnum::RenderViewOption option, int view_index);
    void enableUserPass(int pass_index, bool enable);
    void setRenderStateBit(int material_idx, u32 bit);
    void setDebugTag(const sead::SafeStringBase<char>& tag);
    void setDepthShadowCascadeMask(u32 mask);
    void updateQueueInfo();
    void setLodThreshold(float threshold, int view_index, int lod_index);
    void setReferenceLod(const ModelUnit& ref);
    int getShapeSubMeshNum(int shape_idx) const;

    u16 getVisibilityMask() const { return mVisibilityMask; }

    ModelRenderData* getRenderData() const { return mRenderData; }
    void setRenderData(ModelRenderData* data) { mRenderData = data; }

    ModelUnitDrawArray* getDrawArray() const { return mDrawArray; }
    const agl::cull::OcclusionQuery* getOcclusionQuery() const { return mOcclusionQuery; }

    const MaterialInfo& getMaterialInfo(int material_idx) const {
        return mMaterialInfo[material_idx];
    }

protected:
    friend class ModelMgr;
    friend class ModelProceduralShape;
    friend class ModelRenderUnit;
    friend class ModelUnitDrawArray;

    /// Culls the render units that belong to one view of this model unit.
    template <bool B0, bool B1, bool B2, bool B3>
    u32 calcCulling_(ModelViewData* view_data, int num, ModelQueueResult* result, ModelScene* scene,
                     u32 visibility_mask, u32 opt, int lod, const BranchArg& arg);

    template <bool B0, bool B1, bool B2, bool B3>
    bool calcDrawArray_(ModelQueueResult* result, ModelScene* scene, u32 opt, int lod);

    /// Queues the visible render units of the unit into the render queues of the views that were
    /// produced by calcCulling_. \a tShapeCulling selects the per-shape frustum culling and
    /// \a tShadowCascade the shadow cascade test.
    template <bool tShapeCulling, bool tShadowCascade>
    void pushBackQueue_(ModelQueueResult* result, ModelScene* scene, int lod);

    void updateQueueInfo_();
    void updateQueueInfo_(int material_idx);
    sead::TypedBitFlag<Flag, u8> mFlags;                 // 0x08
    u8 mFrustumCullingIndex;                             // 0x09
    u8 mNumLods;                                         // 0x0a
    sead::BitFlag16 mVisibilityMask;                     // 0x0c
    u8 mDepthShadowCascade;                              // 0x0e
    u8 mRenderOptionFlags;                               // 0x0f
    u16 mShapeNum;                                       // 0x10
    sead::TypedBitFlag<Attribute, u16> mAttributeFlags;  // 0x12
    u16 mCullResult;                                     // 0x14
    u16 mNumVisibleRenderUnits;                          // 0x16
    u32 mFrame;                                          // 0x18
    u16 mCullingId;                                      // 0x1c
    u16 mQueueFlags;                                     // 0x1e
    ModelRenderUnit** mVisibleRenderUnits;               // 0x20
    ModelUnitDrawArray* mDrawArray;                      // 0x28
    QueueData* mQueueData;                               // 0x30
    const agl::cull::OcclusionQuery* mOcclusionQuery;    // 0x38
    sead::Vector4f mUnitBound;                           // 0x40
    sead::Vector4f* mUnitBoundPtr;                       // 0x50
    ViewMaterialInfo* mViewMaterialInfo;                 // 0x58
    ModelViewLodData* mViewData;                         // 0x60
    MaterialInfo* mMaterialInfo;                         // 0x68
    agl::UniformBlock* mUserUniformBlocks[3];            // 0x70
    ModelRenderData* mRenderData;                        // 0x88
    void* mCullCallback;                                 // 0x90
    ModelUnitCallbackStorage mCallback;                  // 0x98
    sead::SafeString mName;                              // 0xb8

#ifdef SEAD_DEBUG
    sead::TypedBitFlag<ORFlag, u8> mORFlags;
#endif
};
KSYS_CHECK_SIZE_NX150(ModelUnit, 0xc8);

/// Checks \a render_unit against the depth shadow cascades of \a shadow for the given view and
/// returns \a flags with the cascade the unit belongs to in its low four bits.
u32 calcShadowCascade(int view_index, ModelRenderUnit* render_unit, ModelSceneShadow* shadow,
                      u32 flags, int lod);

}  // namespace gsys
