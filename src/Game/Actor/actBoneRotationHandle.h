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

/// Handle that applies a rotation around the world axes to a bone, relative to a rotation saved
/// when the handle was first applied.
class BoneRotationHandle : public ksys::act::BoneHandleBase {
public:
    BoneRotationHandle();
    ~BoneRotationHandle() override;

    void setName(const sead::SafeString& name);

    virtual void applyAxesFromSaved(gsys::Model* model);
    virtual bool search(const gsys::Model* model);
    virtual gsys::BoneAccessKey* getKey() { return &mKey.getKey(); }

private:
    /* 0x20 */ bool mIsRotationSaved = false;
    /* 0x24 */ sead::Matrix33f mSavedRotation = sead::Matrix33f::ident;
    // Bitmask of the world axes (X, Y, Z) whose rotation is applied.
    /* 0x48 */ u8 mAxisMask = 0xff;
    /* 0x50 */ sead::SafeString mName;
    /* 0x60 */ gsys::BoneAccessKeyEx mKey;
};

KSYS_CHECK_SIZE_NX150(BoneRotationHandle, 0x98);

}  // namespace uking::act
