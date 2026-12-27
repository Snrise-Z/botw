#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A dragon bone offset handle that also retains the bone's unmodified local transform.
class DragonBoneHandle : public ksys::act::BoneHandleBase {
public:
    ~DragonBoneHandle() override;

    void setName(const sead::SafeString& name);

    virtual void applyToModel(gsys::Model* model);
    virtual bool searchBone(const gsys::Model* model);
    virtual gsys::BoneAccessKey* getKey() { return &mKey.getKey(); }

protected:
    /* 0x20 */ sead::SafeString mName;
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /* 0x68 */ sead::Matrix34f mOffset = sead::Matrix34f::ident;
    /* 0x98 */ sead::Vector3f mScale = sead::Vector3f::ones;
    /* 0xa4 */ sead::Matrix34f mSavedLocal = sead::Matrix34f::ident;
    /* 0xd4 */ sead::Vector3f mSavedScale = sead::Vector3f::ones;
};
KSYS_CHECK_SIZE_NX150(DragonBoneHandle, 0xe0);

}  // namespace uking::act
