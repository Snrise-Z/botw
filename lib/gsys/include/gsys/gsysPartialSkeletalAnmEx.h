#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>

#include "gsys/gsysPartialSkeletalAnmBase.h"

#include <nn/g3d/g3d_AnimObj.h>

namespace sead {
class Heap;
}  // namespace sead

namespace gsys {

class Model;

/// A partial skeletal animation whose bone keys are looked up as the bind flags are added.
class PartialSkeletalAnmEx : public PartialSkeletalAnmBase {
public:
    PartialSkeletalAnmEx();
    ~PartialSkeletalAnmEx() override;

    void initializeImpl_(s32 num, sead::Heap* heap) override;
    BoneAccessKey& getBoneAccessKeyImpl_(s32 index) override;
    const BoneAccessKey& getBoneAccessKeyImpl_(s32 index) const override;

    bool setBindFlag(const Model& model, const sead::SafeString& name,
                     nn::g3d::AnimObj::BindFlag flag);
    bool setBindFlagRecursible(const Model& model, const sead::SafeString& name,
                               nn::g3d::AnimObj::BindFlag flag);

private:
    sead::Buffer<BoneAccessKeyEx> mBoneAccessKeys;  // 0x20
};

}  // namespace gsys
