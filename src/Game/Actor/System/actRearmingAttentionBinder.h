#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Attention binder that re-arms the item's attention clients after the get-item flow finished.
class RearmingAttentionBinder : public AttentionBinder {
public:
    ~RearmingAttentionBinder() override = default;
    void resetPayload() override;

    /// Set once the get-item demo was triggered for the item; while it is set the item's AI waits
    /// for the demo instead of updating its attention clients.
    /* 0x39 */ bool mIsGetItemDemoTriggered{};
    /// Set once the "Buy" message was sent to the shop that sells the item.
    /* 0x3a */ bool mIsBuyMessageSent{};
};
KSYS_CHECK_SIZE_NX150(RearmingAttentionBinder, 0x40);

}  // namespace uking::act
