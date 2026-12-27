#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include <gsys/gsysMaterialAccessKey.h>
#include <gsys/gsysMaterialParamAccessKey.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelAnimation.h>
#include <gsys/gsysModelEnum.h>
#include <gsys/gsysModelUnitGroup.h>

namespace nn::gfx {
class ResTexture;
}

namespace sead {
class Heap;
}

namespace gsys {

class FFLResource;
class G3dResModelEx;
class IModelAccesssHandle;
class IModelRigObj;
class ModelAnimation;
class ModelDebugInfo;
class ModelBone;
class ModelResource;
class ModelScene;
class ModelUnit;

class ModelInfo {
public:
    /// Bits of mFlags.
    enum Flag : u8 {
        /// Normalize the parent bone's basis before using it as this unit's world matrix.
        IgnoreParentScale = 1 << 0,
        /// Shares the LOD of another unit instead of starting a new LOD chain.
        ReferenceLod = 1 << 3,
        /// The unit takes part in world matrix calculations.
        UpdateWorldMatrix = 1 << 4,
        /// Set while the unit takes part in drawing: ModelJobQueue::invoke_ only adds units whose
        /// flag is set to the draw queue, and new units are created with it set. Explode actions
        /// clear it to hide the unit while an explosion effect plays.
        Visible = 1 << 5,
    };

    ModelUnit* mModelUnit;
    /// Next unit in the LOD chain and next visible unit in the draw queue, respectively.
    ModelInfo* mNextLod;
    ModelInfo* mNextVisibleLod;
    BoneAccessKey mParentBone;
    u16 mAccessIndex;
    /// See Flag.
    u8 mFlags = 0;
    /// Light and effect callbacks for this unit, independent of each rig's instance list.
    sead::OffsetList<IModelRigObj> mRigObjects;
};
KSYS_CHECK_SIZE_NX150(ModelInfo, 0x38);

// TODO
class Model : public sead::IDisposer, public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        /// Maximum number of model units the model can hold.
        u32 mModelUnitNum;  // 0x0
        u32 mNumViews;      // 0x4
        bool mRegisterOR;   // 0x8
        bool mCreateLocalLightMap;   // 0x9
        bool mCreateDynamicEnvInfo;  // 0xa
        bool mAssignXluZPrePassID;   // 0xb
        u32 _c;            // 0xc
        /// Opaque 64-bit value copied verbatim to the model.
        u64 mUserData;  // 0x10
    };
    static_assert(sizeof(CreateArg) == 0x18, "CreateArg size mismatch");

    Model();
    ~Model() override;

    static Model* create_(const sead::SafeString& name, const CreateArg& arg, sead::Heap* heap);
    static Model* create(ModelResource* resource, const sead::SafeString& name,
                         const CreateArg& arg, sead::Heap* heap, const FFLResource* ffl);
    static Model* create(ModelResource* resource, const char** names, u32 num_names,
                         const sead::SafeString& name, const CreateArg& arg, sead::Heap* heap,
                         const FFLResource* ffl);
    static Model* postCreateModel_(Model* model, ModelResource* resource, sead::Heap* heap,
                                   bool success);

    ModelAnimation* createAnimation(ModelResource** resource, s32 num,
                                    const ModelAnimation::CreateArg& arg, sead::Heap* heap);
    void destroyAnimation();
    ModelUnitGroup* createUnitGroup(const ModelUnitGroup::CreateArg& arg, sead::Heap* heap);
    static ModelUnit* createModelUnit_(Model* model, ModelResource* resource,
                                       const sead::SafeString& shading_model_name, sead::Heap* heap,
                                       void* arg);
    static void destroy(Model* model);

    /// The caller must not create an indirect cycle: rebuilding the tree assumes finite chains.
    /// Only a direct self-binding and an already overlong parent chain are rejected here.
    bool bindModelToBone(ModelUnit* unit, const int* bone_index, bool ignore_scale);
    void bind(ModelScene* scene);
    /// Returns the access index of the current unit with this name, or -1 if not found.
    s32 searchModelUnitAccessIndex(const sead::SafeString& name) const;
    int searchBone(const sead::SafeString& bone_name) const;
    MaterialAccessKey searchMaterial(const sead::SafeString& material_name) const;
    MaterialParamAccessKey searchMaterialParam(const MaterialAccessKey& key,
                                               const sead::SafeString& param_name) const;

    bool isBounded(int model_unit_index, IModelRigObj* rig) const;
    void pushBack(int model_unit_index, IModelRigObj* rig);
    ModelUnit* pushBack(ModelUnit* unit, bool take_ownership, sead::Heap* heap);
    bool erase(int model_unit_index, IModelRigObj* rig);

    void clear();
    void requestDraw();
    void requestUpdate(u32 flag);
    void requestDelete() { mFlags.set(DeleteRequested); }
    bool isDrawRequested() const { return mRequestFlags.isOn(Draw); }
    void bindToModelScene();
    void setCalcWeight(u32 weight, bool use_fixed_weight);

    void setAutoAnimationFrameRate(f32 rate);
    void forceAutoAnimationFrame(f32 frame);
    void forceUpdateAutoAnimation();

    friend class ModelJobQueue;
    friend class ModelMgr;
    friend class ModelUnitGroup;

    sead::PtrArray<ModelInfo>& getUnits() { return mUnitAccess; }
    const sead::PtrArray<ModelInfo>& getUnits() const { return mUnitAccess; }

    ModelAnimation* getAnimation() const { return mAnimation; }
    /// Applies this model's animation to @a model.
    void applyAnimationTo(Model* model, u32 flags);
    ModelScene* getScene() const { return mScene; }

    const sead::Matrix34f& getMatrix() const { return mMatrix; }
    const sead::Vector3f& getScale() const { return mScale; }

    void updateBounding();
    void getBoundSphere(sead::Sphere<sead::Vector3f>* sphere) const;

    /// The OR of the cull results of the model's units, as a bit set of the views that render it.
    u32 getRenderedFlag() const;
    /// The number of bones of every unit of the model.
    u32 countBoneNum() const;

    /// The largest number of bones among the model's units.
    u32 countBoneMax() const;

    /// The total number of materials across the model's units.
    u32 getMaterialNum() const;
    /// The largest number of materials among the model's units.
    u32 countMaterialMax() const;

    /// Writes the model's bounding box to @a aabb.
    void calcBoundAABB(sead::BoundBox3f* aabb, bool calc_skinned) const;

    f32 getMaxViewDepth(int view_index) const;
    s32 getMaxRenderingGeneration() const;

    void edit_(const G3dResModelEx* model);

    void setMtx(const sead::Matrix34f& mtx) {
        mFlags.set(Dirty);
        mMatrix = mtx;
        safeUpdateWorldMatrix();
    }
    void safeUpdateWorldMatrix();
    void updateWorldMatrix();
    void updateWorldMatrix(int tree_index);

    /// Sets the "Z pre-pass" ID of every material of every unit of this model.
    void setXluZPrePassID(u32 id);
    void resetRenderOption(ModelEnum::RenderOption option);
    void resetRenderViewOption(ModelEnum::RenderViewOption option, int view_index);
    void setEnableToolRendering(bool enabled);
    void mergeLodLevel(int unit_index);
    void setDebugTag(const sead::SafeString& tag);

    /// Bits of mFlags.
    enum Flag {
        /// Marks the local matrix dirty; cleared once the world matrix is recomputed.
        Dirty = 1 << 0,
        CreateLocalLightMap = 1 << 1,
        CreateDynamicEnvInfo = 1 << 2,
        /// Use the given job queue weight instead of deriving it from the model's bone count.
        FixedCalcWeight = 1 << 3,
        /// The model is about to be deleted; pending draw/update requests are dropped.
        DeleteRequested = 1 << 4,
        /// All units share the first unit's Z pre-pass ID.
        AssignXluZPrePassID = 1 << 5,
    };

    /// Bits of mRequestFlags.
    enum RequestFlag {
        /// The model is in use elsewhere, so no draw/update may be requested for it.
        InUse = 1 << 0,
        /// A draw has been requested; the model is queued in the owning scene's job queue.
        Draw = 1 << 1,
        /// An update has been requested.
        Update = 1 << 2,
        /// Both bits are set when the job queue accepts a draw request.
        DrawAccepted = (1 << 3) | (1 << 5),
    };

    /// Assigns the local matrix and marks it dirty, without recomputing the world matrix.
    void setMtxNoUpdate(const sead::Matrix34f& mtx) {
        mFlags.set(Dirty);
        mMatrix = mtx;
    }

    /// Assigns the scale and marks the local matrix dirty, without recomputing the world matrix.
    void setScale(const sead::Vector3f& scale) {
        mFlags.set(Dirty);
        mScale = scale;
    }

    void setBoneLocalMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix,
                            const sead::Vector3f& scale);
    void setBoneLocalRTMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix);
    void setBoneWorldMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix);
    void clearBoneLocalMatrix() const;

    /// Sets (@a visible) or clears the visibility mask bit @a mask_index on every model unit.
    void setVisible(bool visible, s32 mask_index);
    bool isVisible(s32 mask_index) const;
    void setVisibleDirect(u32 mask);
    u32 getVisibleDirect() const;
    void setMaterialVisibleAll(bool visible);
    void clearMaterialTexture();
    void replaceTexture(const nn::gfx::ResTexture* texture, const sead::SafeString& name);
    void replaceTexture(const nn::gfx::ResTexture* texture, const sead::SafeString& name,
                        const MaterialAccessKey& key);

    /// Sets (@a enabled) or clears the depth shadow render view option on every model unit.
    void setEnableRenderToDepthShadow(bool enabled, s32 view_index);
    void setEnableRenderToDepthShadowOnly(bool enabled, s32 view_index);
    void clearModelAccesssHandle();

    // For internal use.
    void add_(IModelAccesssHandle* handle) const;
    void remove_(IModelAccesssHandle* handle) const;
    /// Updates the access handles that are bound to the model units of the model.
    void updateModelAccesssHandle_();
    /// Rebuilds the render tree of the model after a model unit was added or removed.
    void updateTree_();
    /// Returns the pool index of the model unit with the given name, or -1 if there is none.
    s32 searchModelUnitIndex_(const sead::SafeString& name) const;
    sead::CriticalSection& getCS() const { return mCS; }

private:
    bool initialize_(int unit_num, int view_num, sead::Heap* heap);
    bool addModelUnit_(ModelUnit* unit, bool take_ownership, sead::Heap* heap);
    bool canBindToBone_(const ModelInfo& info, const BoneAccessKey& key) const;
    int updateWorldMatrixModelUnit_(ModelInfo* info);
    void gatherBounding_() const;
    bool updateRequestDraw_();
    void updateFromRequest_();

    sead::Buffer<ModelInfo> mUnitPool;
    /// Indices into this array are called "model unit access indices".
    sead::PtrArray<ModelInfo> mUnitAccess;
    /// Current units in world matrix update order, parents before children.
    sead::PtrArray<ModelInfo> mUnitTree;
    sead::Matrix34f mMatrix = sead::Matrix34f::ident;
    sead::Vector3f mScale = sead::Vector3f::ones;
    /// Per-axis multiplier applied to mScale when calculating unbound units' world matrices.
    sead::Vector3f mScaleMultiplier = sead::Vector3f::ones;
    /// Bit 0 marks the local matrix dirty; cleared once the world matrix is recomputed.
    sead::BitFlag8 mFlags = Dirty;
    sead::BitFlag8 mRequestFlags;
    u8 mNumViews = 1;
    u8 mUpdateFlags = 0;
    u16 mNumModels = 0;
    u8 _a6[0xac - 0xa6];  // 0xa6
    u32 mCalcWeight = 0;
    f32 mAutoAnimationFrameRate = 1.0f;
    /// Computed from the visible units unless a bounding sphere is supplied by the caller.
    mutable sead::Sphere<sead::Vector3f> mBoundSphere{sead::Vector3f::zero,
                                                      sead::Mathf::maxNumber()};
    const sead::Sphere<sead::Vector3f>* mBoundSphereOverride = nullptr;
    ModelAnimation* mAnimation;    // 0xd0
    u8 _d8[0xf0 - 0xd8];           // 0xd8
    ModelScene* mScene;            // 0xf0
    ModelUnitGroup* mUnitGroups = nullptr;
    ModelResource* mResource = nullptr;
    u64 mUserData = 0;
    sead::ListNode mCalcListNode;  // 0x110
    sead::ListNode mDrawListNode;  // 0x120
    u8 _130[0x138 - 0x130];        // 0x130
    ModelDebugInfo* mDebugInfo;    // 0x138
    mutable sead::CriticalSection mCS;
    mutable sead::OffsetList<IModelAccesssHandle> mHandleList;
    sead::FixedSafeString<256> mName{"名称未設定"};
    u32 mRegisterIndex;      // 0x2b0
    u8 _2b4[0x2b8 - 0x2b4];  // 0x2b4
};
KSYS_CHECK_SIZE_NX150(Model, 0x2b8);

}  // namespace gsys
