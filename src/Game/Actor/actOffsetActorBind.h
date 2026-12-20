#pragma once

#include <gsys/gsysModelAccessKey.h>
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

/// An ActorBind that attaches a model to a bone of the actor referenced by its link, offset by a
/// transform relative to one of the attached actor's bones.
class BoneOffsetActorBind : public ksys::act::ActorBind {
public:
    BoneOffsetActorBind();

    void update(sead::Matrix34f* mtx) override;
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override;

    /// Name of the bone of the actor referenced by the link.
    /* 0x28 */ const char* mLinkedBoneName = nullptr;
    /// Name of the bone of the actor this bind is attached to.
    /* 0x30 */ const char* mBoneName = nullptr;
    /// Key resolved from #mLinkedBoneName.
    /* 0x38 */ gsys::BoneAccessKey mLinkedBoneKey;
    /// Key resolved from #mBoneName.
    /* 0x3c */ gsys::BoneAccessKey mBoneKey;
    /// Transform of the bound bone relative to the two bones above.
    /* 0x40 */ sead::Matrix34f mOffsetMtx;
    /// Determines how the transform is applied; 0 is the default.
    /* 0x70 */ u32 mBindType = 0;
};
KSYS_CHECK_SIZE_NX150(BoneOffsetActorBind, 0x78);

}  // namespace uking::act
