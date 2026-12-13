#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Offsets a local bone by a random translation and rotation within the configured bounds.
class SetLocalBoneOffsetRandom : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetLocalBoneOffsetRandom, ksys::act::ai::Behavior)
public:
    explicit SetLocalBoneOffsetRandom(const InitArg& arg);
    ~SetLocalBoneOffsetRandom() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ sead::SafeString mBoneName;
    /* 0x38 */ const sead::Vector3f* mTransOffsetMax{};
    /* 0x40 */ const sead::Vector3f* mTransOffsetMin{};
    /* 0x48 */ const sead::Vector3f* mRotOffsetMax{};
    /* 0x50 */ const sead::Vector3f* mRotOffsetMin{};
    /* 0x58 */ ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(SetLocalBoneOffsetRandom, 0x100);

}  // namespace uking::behavior
