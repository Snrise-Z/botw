#pragma once

#include "KingSystem/Resource/resScriptBaseMaybe.h"

namespace ksys::res {

class Script : public ScriptBaseMaybe {
    SEAD_RTTI_OVERRIDE(Script, ScriptBaseMaybe)
public:
    ~Script() override;
};

}  // namespace ksys::res
