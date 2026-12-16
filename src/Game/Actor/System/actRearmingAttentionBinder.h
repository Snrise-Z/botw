#pragma once

#include "Game/Actor/System/actAttentionBinder.h"

namespace uking::act {

class RearmingAttentionBinder : public AttentionBinder {
public:
    ~RearmingAttentionBinder() override = default;
    void resetPayload() override;

    /// Set by handleGetItemMessage() once it has started the "get item" demo for the item actor
    /// that the binder was armed for.
    /* 0x39 */ bool mTriggeredGetItemDemo{};
    /// Set by handleGetItemDemo() once it has forwarded the message to a for-sale link target.
    /* 0x3a */ bool mHandledForSaleMessage{};
};
KSYS_CHECK_SIZE_NX150(RearmingAttentionBinder, 0x40);

}  // namespace uking::act
