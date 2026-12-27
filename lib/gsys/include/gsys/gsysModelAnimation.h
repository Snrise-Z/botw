#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>

#include <nn/g3d/g3d_ICalculateBlendWeightCallback.h>
#include <nn/g3d/g3d_SkeletalAnimObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysG3dResAnimationEx.h"
#include "gsys/gsysIModelAnimationCallback.h"
#include "gsys/gsysMaterialAnmSlot.h"
#include "gsys/gsysModelAnimationDebugInfo.h"
#include "gsys/gsysSkeletalAnimBlender.h"
#include "gsys/gsysSkeletalAnm.h"
#include "gsys/gsysSkeletalAnmSlot.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResFile;
struct SkeletonData;
}

namespace gsys {

class Model;
class ModelNW;
class ModelResource;
class PartialSkeletalAnmBase;

class ModelAnimation : public nn::g3d::ICalculateBlendWeightCallback, public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        u32 mSkeletalAnimNum;  // 0x0
        u32 mMaterialAnimNum;  // 0x4
        /// The skeleton each animation resource is retargeted to, or null when it is not
        /// retargeted (in which case the whole array is null).
        nn::g3d::SkeletonData** mSkeletons;  // 0x8
    };

    /// The skeletal animation object builder the animation is created from. The caller fills it in
    /// to share the animation frame caches of an already created animation.
    struct CreateResult : nn::g3d::SkeletalAnimObj::Builder {};

    /// The partial skeletal animation slot indices of one model unit.
    struct SkeletalAnmData {
        sead::Buffer<u16> mSlotIndices;  // 0x00
        u16 mSlotCount;                  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(SkeletalAnmData, 0x18);

    /// The data of one material animation of the model resource.
    struct MaterialAnmData {
        G3dResAnimationEx* mAnimation;   // 0x00
        sead::Buffer<s16> mUnitIndices;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(MaterialAnmData, 0x18);

    /// Creates the animation of `model` from the model resources `resource` and returns it.
    static ModelAnimation* create(ModelResource** resource, const nn::g3d::ResModel** resModel,
                                  s32 num, const CreateArg& arg, Model* model, CreateResult* result,
                                  sead::Heap* heap, sead::Heap* heap2);
    /// Destroys an animation created with create().
    static void destroy(ModelAnimation* animation);

    /// Initializes the animation after it was allocated by create().
    void initialize_(ModelResource** resource, const nn::g3d::ResModel** resModel, s32 num,
                     const CreateArg& arg, Model* model, CreateResult* result, sead::Heap* heap,
                     sead::Heap* heap2);

    void finalize();
    ~ModelAnimation() override;

    /// Returns the number of skeletal animations held by the model resource.
    s32 getSkeletalAnmNum() const { return mSkeletalAnms.size(); }

    s32 getMaterialAnmNum(MaterialAnmType type) const;
    sead::SafeString getMaterialAnmSlotName(s32 index) const;
    AnimationAccessKey<MaterialAnmType> searchMaterialAnmKey(MaterialAnmType type,
                                                             const sead::SafeString& name) const;
    void setSkeletalAnmByKey(s32 index, AnimationAccessKey<SkeletalAnmType> key,
                             const PartialSkeletalAnmBase* partial);
    void setMaterialAnmByKey(s32 index, AnimationAccessKey<MaterialAnmType> key, f32 frame);
    f32 setMaterialAnmFrame(s32 index, f32 frame);
    void applyMaterialAnm(Model* model);

    sead::SafeString getMaterialAnmName(AnimationAccessKey<MaterialAnmType> key) const;
    s32 getMaterialAnmTextureList(Model* model, AnimationAccessKey<MaterialAnmType> key, f32 frame,
                                  const char** out_names, s32 max_count);
    void resetMaterialAnmBind(s32 index);
    AnimationAccessKey<SkeletalAnmType> searchSkeletalKey(const sead::SafeString& name) const;
    const nn::g3d::ResFile* searchResFile(AnimationAccessKey<SkeletalAnmType> key) const;
    void clearSkeletalAnm(s32 index);
    void applySkeletalAnm(Model* model);
    void applySkeletalAnm(s32 index, ModelNW* unit, bool);
    void enableBlendBoneWeightCallback(bool enable);
    bool isMaterialAnmLooped(AnimationAccessKey<MaterialAnmType> key) const;

    sead::Buffer<SkeletalAnmSlot>& getSkeletalAnmSlots() { return mSkeletalAnmSlots; }
    sead::Buffer<MaterialAnmSlot>& getMaterialAnmSlots() { return mMaterialAnmSlots; }

    void setAnimationDebugInfo(ModelAnimationDebugInfo* info) { mAnimationDebugInfo = info; }

    /// Rebinds the skeletal animations of the model units.
    void forceRebindSkeletalAnm();
    /// Rebinds the material animations of the model units.
    void forceRebindMaterialAnm();

    void Exec(nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg) override;

private:
    void initializeSkeletalAnm_(const nn::g3d::ResModel** resModel, const CreateArg& arg,
                                Model* model, CreateResult* result, sead::Heap* heap);
    void initializeMaterialAnm_(const CreateArg& arg, Model* model, CreateResult* result,
                                sead::Heap* heap);

    template <MaterialAnmType type>
    u32 initMaterialAnmData_(Model* model, sead::Heap* heap, u32* size, u32* alignment);

    void applySkeletalAnmImpl_(s32 index, ModelNW* unit);

    const MaterialAnmData& getMaterialAnmData_(MaterialAnmType type, s32 index) const {
        if (type != MaterialAnmType::Fsp)
            index += mMaterialAnmTypeEndIndex[int(type) - 1];
        return mMaterialAnmData[index];
    }
    template <MaterialAnmType type>
    bool isMaterialAnmLooped_(s32 index) const;
    s32 setMaterialAnmByKey_(s32 index, AnimationAccessKey<MaterialAnmType> key, f32 frame,
                             s32 binding);
    template <MaterialAnmType type>
    s32 setMaterialAnm_(AnimationAccessKey<MaterialAnmType> key, s32 index, s32 binding);

    /// The partial skeletal animation data of every model unit.
    sead::Buffer<SkeletalAnmData> mSkeletalAnmData;  // 0x10
    /// Blends the skeletal animations that are applied to the model.
    nn::g3d::SkeletalAnimBlender mSkeletalAnimBlender;  // 0x20

    sead::Buffer<SkeletalAnmSlot> mSkeletalAnmSlots;  // 0x40
    sead::Buffer<MaterialAnmSlot> mMaterialAnmSlots;  // 0x50
    sead::Buffer<SkeletalAnm> mSkeletalAnms;          // 0x60
    /// The run-time data of every material animation of the resources.
    sead::Buffer<MaterialAnmData> mMaterialAnmData;  // 0x70

    /// The index one past the last entry of each material animation type in mMaterialAnmData.
    u16 mMaterialAnmTypeEndIndex[6] = {};  // 0x80
    u32 _8c;                               // 0x8c

    /// Set by the actor that owns the model; it is notified while the animations of the model are
    /// applied.
    IModelAnimationCallback* mCallback = nullptr;  // 0x90

    /// The resources the animations were created from.
    sead::PtrArray<ModelResource> mResources;  // 0x98

    u32 _a8 = 0;                         // 0xa8
    u32 mMaterialAnimObjMemorySize = 0;  // 0xac
    u16 mMaterialMaxNum = 0;             // 0xb0
    u16 mBoneMaxNum = 0;                 // 0xb2
    u16 mMaterialAnmNum = 0;             // 0xb4
    u16 mCurrentSkeletalAnmIndex = 0;    // 0xb6
    /// The model the animation is applied to.
    ModelNW* mModelNW = nullptr;  // 0xb8

    ModelAnimationDebugInfo* mAnimationDebugInfo = nullptr;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(ModelAnimation, 0xc8);

// The material animation data builders of the six material animation types are defined in this
// class's translation unit; the declarations here are explicit instantiation declarations so that
// callers only need the external symbols.
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Fsp>(Model*, sead::Heap*,
                                                                               u32*, u32*);
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Fcl>(Model*, sead::Heap*,
                                                                               u32*, u32*);
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Fts>(Model*, sead::Heap*,
                                                                               u32*, u32*);
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Ftp>(Model*, sead::Heap*,
                                                                               u32*, u32*);
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Fvb>(Model*, sead::Heap*,
                                                                               u32*, u32*);
extern template u32 ModelAnimation::initMaterialAnmData_<MaterialAnmType::Fvm>(Model*, sead::Heap*,
                                                                               u32*, u32*);

}  // namespace gsys
