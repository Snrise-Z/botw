#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

/// Describes the stage that is being loaded and owns the data needed to run it.
class StageBinder {
    SEAD_RTTI_BASE(StageBinder)

public:
    virtual ~StageBinder() = default;
};

/// Creates and initialises the stage binder used for the title screen.
/// The body (0x71007b8bec) has not been decompiled yet; only its signature is known.
void createTitleStageBinder(s32 a1, bool a2);

}  // namespace uking
