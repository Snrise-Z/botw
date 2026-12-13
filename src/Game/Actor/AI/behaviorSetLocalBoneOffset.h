#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetLocalBoneOffset : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetLocalBoneOffset, ksys::act::ai::Behavior)
public:
    explicit SetLocalBoneOffset(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0xc8];
};
KSYS_CHECK_SIZE_NX150(SetLocalBoneOffset, 0xf0);

}  // namespace uking::behavior
