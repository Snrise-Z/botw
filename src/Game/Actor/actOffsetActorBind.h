#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An ActorBind that binds a model to the actor it is attached to through a transform offset.
class OffsetActorBind : public ksys::act::ActorBind {
public:
    OffsetActorBind();

    void update(sead::Matrix34f* mtx) override;
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override;

    /// The transform of the bound actor relative to the actor this bind is attached to.
    /* 0x28 */ sead::Matrix34f mOffsetMtx = sead::Matrix34f::ident;
    /// The actor the offset is computed from.
    /* 0x58 */ ksys::act::BaseProcLink mProcLink;
    /// Name of the bone the model is bound to.
    /* 0x68 */ sead::SafeString mBoneName;
};
KSYS_CHECK_SIZE_NX150(OffsetActorBind, 0x78);

}  // namespace uking::act
