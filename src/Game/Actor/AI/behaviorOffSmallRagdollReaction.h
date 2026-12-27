#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class OffSmallRagdollReaction : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OffSmallRagdollReaction, ksys::act::ai::Behavior)
public:
    explicit OffSmallRagdollReaction(const InitArg& arg);
    ~OffSmallRagdollReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ bool mWasEnabled = true;
};
KSYS_CHECK_SIZE_NX150(OffSmallRagdollReaction, 0x30);

}  // namespace uking::behavior
