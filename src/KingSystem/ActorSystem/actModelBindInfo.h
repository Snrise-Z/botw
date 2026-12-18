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

    /// Invalidates the key this bind info is using.
    void resetKey(BaseProcLink* link) override;

    /* 0x28 */ const char* mBoneName{};
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /* 0x68 */ sead::Matrix34f mMtx;
    /// Determines how the engine applies the bind. The meaning of the individual values is
    /// not fully known yet; 0 is the default.
    /* 0x98 */ u32 mBindType;

protected:
    void update(sead::Matrix34f* mtx) override;
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override;
};
KSYS_CHECK_SIZE_NX150(ModelBindInfo, 0xa0);

}  // namespace ksys::act
