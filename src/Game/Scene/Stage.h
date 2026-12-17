#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

class StageArg;

/// Base class of the stage objects that StageFactory creates for a StageBinder. A stage owns the
/// actors and objects that make up one loaded stage.
class Stage {
    SEAD_RTTI_BASE(Stage)

public:
    virtual ~Stage() = default;

    /// Identifies the kind of stage; the value matches the owning binder's getType().
    virtual s32 getStageType() const = 0;
    /// Initialises the stage from the binder's stage argument, which may be null.
    virtual bool init(StageArg* arg) = 0;
};

}  // namespace uking
