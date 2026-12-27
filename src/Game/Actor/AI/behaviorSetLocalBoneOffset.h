#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetLocalBoneOffset : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetLocalBoneOffset, ksys::act::ai::Behavior)
public:
    explicit SetLocalBoneOffset(const InitArg& arg);
    ~SetLocalBoneOffset() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    sead::SafeString mBoneName;
    const sead::Vector3f* mTransOffset = nullptr;
    const sead::Vector3f* mRotOffset = nullptr;
    ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(SetLocalBoneOffset, 0xf0);

}  // namespace uking::behavior
