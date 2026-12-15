#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include <prim/seadLongBitFlag.h>
#include "KingSystem/Physics/Rig/physBoneAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelUnit;
}  // namespace gsys

namespace ksys::phys {

namespace detail {
class ModelSkeleton;
}

class ModelBoneAccessor : public BoneAccessor {
public:
    enum class EnableScale : bool { Yes = true, No = false };

    class ModelBoneFilter {
    public:
        using BoneBitSet = sead::LongBitFlag<1024>;

        /// Returns the number of bones after filtering.
        virtual int filter(BoneBitSet* bones_to_keep, const gsys::ModelUnit& model_unit) = 0;
    };

    ModelBoneAccessor();
    ~ModelBoneAccessor() override;

    bool init(const hkaSkeleton* skeleton, gsys::Model* model, sead::Heap* heap);

    bool init(gsys::Model* model, int model_unit_index, sead::Heap* heap,
              ModelBoneFilter* bone_filter);

    void finalize() override;

    int findBoneIndex(const gsys::BoneAccessKey& key) const;
    const char* getBoneName(int index) const;

    void copyModelPoseToHavok(EnableScale enable_scale) const;
    void copyHavokPoseToModel(EnableScale enable_scale) const;

    /// Stops copyHavokPoseToModel from updating the model transform of the bone at @a bone_idx.
    void disableModelPoseUpdate(int bone_idx) {
        mBoneAccessKeys(bone_idx).mUpdateModelPose = false;
    }

    /// Overrides the scale handling of copyModelPoseToHavok.
    /// 0 = use the caller's EnableScale argument, 1 = never copy scale, 2 = always copy scale.
    static int& getScaleMode();
    /// When set, bone scales are checked even when copying scale is enabled.
    static bool& getEnableScaleChecks();

protected:
    struct BoneAccessKey {
        gsys::BoneAccessKeyEx key;
        /// Whether copyModelPoseToHavok updates the Havok pose of this bone.
        bool mUpdateHavokPose;  // 0x38
        /// Whether copyHavokPoseToModel updates the model transform of this bone.
        bool mUpdateModelPose;  // 0x39
    };
    KSYS_CHECK_SIZE_NX150(BoneAccessKey, 0x40);

    gsys::ModelUnit* getModelUnit(int bone_idx) const;

    gsys::Model* mModel{};
    sead::Buffer<BoneAccessKey> mBoneAccessKeys;
    sead::Vector3f mTranslate = sead::Vector3f::zero;
    detail::ModelSkeleton* mModelSkeleton{};
};

}  // namespace ksys::phys
