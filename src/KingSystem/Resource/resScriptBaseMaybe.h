#pragma once

#include "KingSystem/Resource/resResource.h"

namespace ksys::res {

/// Intermediate base shared by all resource types that are implemented as scripts.
class ScriptBaseMaybe : public Resource {
    SEAD_RTTI_OVERRIDE(ScriptBaseMaybe, Resource)
public:
    ~ScriptBaseMaybe() override = default;
};

}  // namespace ksys::res
