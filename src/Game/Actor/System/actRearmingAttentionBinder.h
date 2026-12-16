#pragma once

#include "Game/Actor/System/actAttentionBinder.h"

namespace uking::act {

class RearmingAttentionBinder : public AttentionBinder {
public:
    ~RearmingAttentionBinder() override;
    void resetPayload() override;
};

}  // namespace uking::act
