#pragma once

#include "Game/Actor/AI/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

/// Base behaviour for barrier actors that guard an xlink effect.
class GuardFrontBarrierBase : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(GuardFrontBarrierBase, OnStateXLinkCreate)
public:
    explicit GuardFrontBarrierBase(const InitArg& arg);
    ~GuardFrontBarrierBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool shouldEmitXLink() override;
};
KSYS_CHECK_SIZE_NX150(GuardFrontBarrierBase, 0x78);

}  // namespace uking::behavior
