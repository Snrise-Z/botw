#pragma once

#include "KingSystem/Resource/resResource.h"

namespace ksys::res {

/// Base class for resources that are loaded from a script file.
class ScriptBaseMaybe : public Resource {
    SEAD_RTTI_OVERRIDE(ScriptBaseMaybe, Resource)
public:
    ~ScriptBaseMaybe() override;
};

class Script : public ScriptBaseMaybe {
    SEAD_RTTI_OVERRIDE(Script, ScriptBaseMaybe)
public:
    ~Script() override;
};

}  // namespace ksys::res
