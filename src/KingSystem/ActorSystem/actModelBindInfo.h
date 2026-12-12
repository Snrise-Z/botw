#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Stores the model/bone a model-related object is bound to.
class ModelBindInfo : public ActorBind {
    SEAD_RTTI_OVERRIDE(ModelBindInfo, ActorBind)
public:
    ModelBindInfo();

protected:
    /* 0x28 */ u64 _28 = 0;
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /* 0x68 */ sead::Matrix34f mMtx;
    /* 0x98 */ u32 _98 = 0;
};
KSYS_CHECK_SIZE_NX150(ModelBindInfo, 0xa0);

}  // namespace ksys::act
