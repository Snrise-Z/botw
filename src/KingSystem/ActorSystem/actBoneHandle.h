#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneHandle : public BoneHandleBase {
public:
    BoneHandle();
    ~BoneHandle() override {}

    void setName(const sead::SafeString& name);

    sead::Matrix34f& getMtx() { return mMtx; }
    const sead::Matrix34f& getMtx() const { return mMtx; }

private:
    /* 0x20 */ sead::SafeString mName = sead::SafeString::cEmptyString;
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /* 0x68 */ sead::Matrix34f mMtx;
    /* 0x98 */ sead::Vector3f mScale;
};

}  // namespace ksys::act
