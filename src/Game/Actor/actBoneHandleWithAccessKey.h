#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace uking::act {

/// Bone handle that stores the transform to apply to a bone and a bone access key, and can apply
/// the transform in model space.
class BoneHandleWithAccessKey : public ksys::act::BoneHandleBase {
public:
    BoneHandleWithAccessKey();
    ~BoneHandleWithAccessKey() override;

    virtual void applyBoneLocalMtxFromModelSpaceMaybe(gsys::Model* model);
    virtual bool search(const gsys::Model* model);
    virtual gsys::BoneAccessKey* getKey() { return &mKey.getKey(); }

    sead::Matrix34f& getMtx() { return mMtx; }
    void setApplyToChildren(bool apply) { mApplyToChildren = apply; }

protected:
    /* 0x20 */ sead::Matrix34f mMtx = sead::Matrix33f::ident;
    /* 0x50 */ sead::SafeString mName;
    /* 0x60 */ gsys::BoneAccessKeyEx mKey;
    /// Whether the transform should also be applied to the bone's children.
    /* 0x98 */ bool mApplyToChildren = false;
};
/// Sets the name of @a handle and resets its key, unless the handle is already bound to a bone.
void setBoneHandleNameMaybe(BoneHandleWithAccessKey* handle, const sead::SafeString& name);

KSYS_CHECK_SIZE_NX150(BoneHandleWithAccessKey, 0xa0);

}  // namespace uking::act
