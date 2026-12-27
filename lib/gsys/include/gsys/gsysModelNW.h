#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemAddr.h>
#include <math/seadMatrix.h>
// The model object of the NintendoWare SDK declares the skeleton, shape, material and view
// calculations that this unit calls on it.
#include <nn/g3d/g3d_ModelObj.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/gfx/gfx_Types.h>
#include <prim/seadDelegate.h>

#include "gsys/gsysModelAutoAnimation.h"
#include "gsys/gsysModelRenderUnitNW.h"
#include "gsys/gsysModelUnit.h"

namespace agl {
class DrawContext;
class UniformBlock;

namespace lght {
class LightMapMgr;
class LocalLightMapObj;
}  // namespace lght
}  // namespace agl

namespace nn::util::neon {
struct MatrixRowMajor4x4fType;
}

namespace gsys {

class G3dResModelEx;
class ModelDynamicEnvInfo;

// XXX: bad name. This doesn't reflect the fact that ModelNW is a ModelUnit, not a Model.
// TODO
class ModelNW : public ModelUnit,
                public nn::g3d::ICalculateWorldCallback,
                public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(ModelNW, ModelUnit)

public:
    friend class ModelRenderUnitNW;

    struct BoneCallbackArg {
        /// The index of the bone the callback is invoked for; the callback can change it to keep
        /// the world calculation going with another bone.
        u32 mBoneIndex;            // 0x00
        u8 _04[0x4];               // 0x04
        sead::Matrix34f* mMatrix;  // 0x08
        nn::util::Float3* mScale;  // 0x10
    };

    /// Argument used to (re)create a model unit.
    struct CreateArg {
        CreateArg();

        nn::g3d::ResModel* mResModel;        // 0x00
        int mLodLevelNum;                    // 0x08
        int mBufferNum;                      // 0x0c
        ModelAutoAnimation* mAutoAnimation;  // 0x10
        bool mCreateLocalLightMap;           // 0x18
        bool mCreateDynamicEnvInfo;          // 0x19
    };

    /// State that is preserved when a render unit is recreated.
    struct RenderUnitInitData {
        u8 mValid;                  // 0x00
        u8 _01[0x3];                // 0x01
        u32 mPassPriority;          // 0x04
        u8 mSubMeshPriorities[15];  // 0x08
    };

    /// Per-material data stored in the material object's user data pointer.
    struct MaterialUserData {
        ModelNW* mModel;     // 0x00
        u16 mMaterialIndex;  // 0x08
        u8 _0a[0x6];         // 0x0a
        u32 _10;             // 0x10
    };

    using BoneCallback = sead::IDelegate1<BoneCallbackArg*>;
    using BoneCallbackStorage = sead::AnyDelegate1<BoneCallbackArg*>;

    ModelNW();
    ~ModelNW() override;

    bool initialize(nn::g3d::ResModel* res_model, int lod_level_num, sead::Heap* heap);
    bool initialize(const CreateArg& arg, sead::Heap* heap);

    static int getSubMeshRangeNum(int lod, int num);

    bool createLocalLightMapObj(sead::Heap* heap, bool create_draw_array);
    void setShapeInstanceValue(float value);
    void setDisplayListDirty();
    void setDisplayListDirty(int shape_index);

    static void getMaterialUserData(ModelNW** model, u16* index, const void* user_data);

    void setCallbackBoneIndex(int bone_index);

    static void BoneVisibilityCallback(nn::g3d::ModelObj* obj, int bone_index);
    static void MaterialVisibilityCallback(nn::g3d::ModelObj* obj, int material_index);
    static void TextureChangeCallback(nn::g3d::MaterialObj* material, int material_index);

    ModelRenderUnitNW* createRenderUnit_(int shape_index, RenderUnitInitData* init_data, u64 size,
                                         sead::Heap* heap);
    bool initRenderUnit_(ModelRenderUnitNW* render_unit, int shape_index,
                         const RenderUnitInitData& init_data, sead::Heap* heap);

    const nn::g3d::SkeletonObj* getSkeletonObj() const { return mModelObj.GetSkeleton(); }

    nn::g3d::ModelObj* getModelObj() { return &mModelObj; }
    const nn::g3d::ModelObj* getModelObj() const { return &mModelObj; }
    ModelAutoAnimation* getAutoAnimation() const { return mAutoAnimation; }

    const agl::lght::LocalLightMapObj* getReferenceLocalLightMapObj() const;
    void edit(const G3dResModelEx* model);
    ModelRenderUnit* getModelRenderUnit(int idx) override;
    const ModelRenderUnit* getModelRenderUnit(int idx) const override;

protected:
    ModelUnitDrawArray* createDrawArray(const ModelUnitDrawArray::CreateArg& arg,
                                        sead::Heap* heap) override;

    virtual void drawDetail(agl::DrawContext* context) const;
    virtual ModelRenderUnitNW* createRenderUnitNW(int shape_index, sead::Heap* heap);

    virtual void calcBounding_();  // NOLINT(bugprone-virtual-near-miss)
    virtual void calcGPUSkinning_();

    void Exec(nn::g3d::ICalculateWorldCallback::CallbackArg& arg,
              nn::g3d::WorldMtxManip& world_mtx_manip) override;

public:
    int searchBoneIndex(const sead::SafeString& bone_name) const override;
    sead::SafeString getBoneName(int bone_idx) const override;
    int getBoneParentIndex(int bone_idx) const override;
    void setBoneVisible(int bone_idx, bool visible) override;
    bool isBoneVisible(int bone_idx) const override;
    int getMaterialNum() const override;
    void setMaterialVisible(int material_idx, bool visible) override;
    bool isMaterialVisible(int material_idx) const override;
    int getShapeNum() const override;
    void clearTexture(int material_idx) override;
    void setMaterialShaderAssignVariation(int material_idx, ModelEnum::ShaderAssignType assign_type,
                                          int value) override;
    void enableReverseCulling(int material_idx, bool enable) override;
    bool isReverseCullingEnabled(int material_idx) const override;
    void setLodLevelNum(int lod_level_num) override;
    void* createSubMeshRangeBuffer(sead::Heap* heap) const override;
    void setSubMeshRangeBuffer(int view_index, void* buffer) override;
    void setSubMeshRangeBufferVisible(int view_index, int shape_index,
                                      const bool* visible) override;
    void bind(const ModelScene* scene) override;
    void syncResource() override;
    void setBoneWorldMatrix(const sead::Matrix34f& matrix, int bone_idx) override;
    void getBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const override;
    void safeGetBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const override;
    sead::Matrix34f* getBoneWorldMatrixPtr(int bone_idx) const override;
    void calcBoundAABB(sead::BoundBox3f* aabb, bool calc_skinned) const override;
    void calcBounding() override;
    void postCalcWorld(const ModelScene* scene, u32 flags, u32, const ModelViewData*, int) override;
    void calcBeforeDraw(ModelScene* scene, const ModelViewData* model_view_data, int num) override;
    void forceCalcDrawSetup() override;
    bool isDefaultRenderOptionEnabled(int material_idx,
                                      ModelEnum::RenderOption option) const override;
    bool isDefaultRenderViewOptionEnabled(int material_idx, ModelEnum::RenderViewOption option,
                                          int view_index) const override;
    void setUserUniformBlock(int index, agl::UniformBlock* block) override;
    bool check(BoolType type) const override;

private:
    friend class ModelAnimation;
    friend class ModelAutoAnimation;
    friend class ModelUnitDrawArray;
    friend class ModelDynamicEnvInfo;
    friend class ShaderContext;

    ModelRenderUnitNW* allocAndInitRenderUnitNW(int shape_index, sead::Heap* heap);

    static bool isVisibilityBitSet(const u32* flags, int index) {
        return (flags[index >> 5] & (1u << (index & 31))) != 0;
    }

    /// Marks every buffer's display list as dirty.
    u8 calcDisplayListDirtyMask() const {
        return static_cast<u8>((mDisplayListDirtyMask & 0xf0) | ((1 << mBufferNum) + 0xff));
    }

    /// Marks every buffer's material as dirty.
    u8 calcMaterialDirtyMask() const {
        return static_cast<u8>((((1 << mBufferNum) + 0xff) << 4) | (mDisplayListDirtyMask & 0xf));
    }

    /// The lod level the skeleton, shape and material calculations of the model run for; it is
    /// stored below the lod level count that setLodLevelNum() writes into mLodLevelNum.
    int getLodLevel() const { return mLodLevelNum & 0x3; }

    u8 mLodLevelNum = 4;          // 0x0d8
    nn::g3d::ModelObj mModelObj;  // 0x0e0

    /// Flags of mFlags.
    enum Flag : u8 {
        /// The set of render units the model draws changed, so its bounds have to be recalculated.
        Flag_BoundsDirty = 1 << 1,
        /// A caller asked for a bone's world matrix through getBoneWorldMatrixPtr().
        Flag_WorldMtxRequested = 1 << 2,
        /// The bone callback the skeleton invokes for the selected bone is installed.
        Flag_CalcWorldCallback = 1 << 4,
        /// The local matrices of the bones have to be updated.
        Flag_LocalMatrixUpdate = 1 << 5,
        /// A skeletal animation has been applied to the skeleton.
        Flag_SkeletalAnimation = 1 << 6,
        /// The model was edited, so its materials and shapes have to be re-created.
        Flag_Edited = 1 << 7,
    };

    mutable u8 mFlags = 0;         // 0x170
    u8 mDisplayListDirtyMask = 0;  // 0x171
    u8 mBufferNum = 2;             // 0x172
    /// LOD to retain across a buffer swap, normally the level selected for the last draw.
    u8 mPreviousLodLevel = 0;  // 0x173
    /// The lod level the model is drawn at; 0xff while the model is visible in no view.
    u8 mDrawLodLevel = 0xff;  // 0x174
    /// The flags the model's debug detail text reports; the bits are grouped by the LOD, world,
    /// bound and material state of the model.
    u32 mDetailFlags = 0;                                                     // 0x178
    ModelRenderUnitNW** mRenderUnits = nullptr;                               // 0x180
    ModelAutoAnimation* mAutoAnimation = nullptr;                             // 0x188
    ModelDynamicEnvInfo* mDynamicEnvInfo = nullptr;                           // 0x190
    const agl::lght::LightMapMgr* mLightMapMgr = nullptr;                     // 0x198
    nn::util::neon::MatrixRowMajor4x4fType* mBoneWorldMtxArray = nullptr;     // 0x1a0
    u64 _1a8;                                                                 // 0x1a8
    BoneCallbackStorage mBoneCallback;                                        // 0x1b0
    agl::GPUMemAddrBase mBlockBuffer;                                         // 0x1d0
    nn::gfx::MemoryPool mMemoryPool;                                          // 0x1e8
};
KSYS_CHECK_SIZE_NX150(ModelNW, 0x308);

}  // namespace gsys
