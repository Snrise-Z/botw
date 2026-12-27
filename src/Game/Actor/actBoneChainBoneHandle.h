#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class BoneChain;
}

namespace sead {
class Heap;
}

namespace uking::act {

/// Tracks the tip of a bone chain relative to its pose at binding time.
class BoneChainBoneHandle : public ksys::act::BoneHandleBase {
public:
    ~BoneChainBoneHandle() override;

    /// Sets up a new chain. If already bound, the handle keeps its original bone name.
    bool initFromModelBone(sead::Heap* heap, gsys::Model* model, const sead::SafeString& name);

    f32 getRotationWeight() const { return mRotationWeight; }
    void setRotationWeight(f32 weight) { mRotationWeight = weight; }

    /// Corrects the tip on the chain's model, preserving the animated local translation.
    virtual void applyToModel(gsys::Model* model);
    virtual bool search(const gsys::Model* model);
    virtual gsys::BoneAccessKey* getKey() { return &mKey.getKey(); }

private:
    /* 0x20 */ gsys::BoneAccessKeyEx mKey;
    /* 0x58 */ sead::SafeString mBoneName;
    /* 0x68 */ f32 mRotationWeight = 0.0f;
    /* 0x70 */ ksys::phys::BoneChain* mBoneChain = nullptr;
    /* 0x78 */ sead::Matrix34f mBindLocal = sead::Matrix34f::ident;
    /* 0xa8 */ sead::Matrix34f mBindAccumulated = sead::Matrix34f::ident;
};
KSYS_CHECK_SIZE_NX150(BoneChainBoneHandle, 0xd8);

}  // namespace uking::act
