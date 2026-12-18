#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

/// One of the small receivers that a StageBinder embeds and that the stage enables once it has
/// finished loading.
class StageReceiver {
    SEAD_RTTI_BASE(StageReceiver)

public:
    bool isEnabled() const { return mEnabled; }
    void setEnabled(bool enabled) { mEnabled = enabled; }

private:
    /* 0x08 */ bool mEnabled = false;
};

}  // namespace uking
